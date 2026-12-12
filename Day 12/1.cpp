#include <bits/stdc++.h>
using namespace std;

static const long long INF = (1LL << 62);
static const int SIDE = 19;
static const int PORTS = 4;

// Side numbering: 0 = North, 1 = East, 2 = South, 3 = West.
struct Port
{
    int side;
    long long pos; // Position along this side, measured in base-room units.
};

struct Component
{
    vector<Port> ports;
    vector<vector<long long>> dist;
};

struct Room
{
    char name;
    array<string, SIDE> recursiveMap;
    array<string, SIDE> mundaneMap;
};

struct Edge
{
    int to;
    long long weight;
};

struct NodeInfo
{
    int childRow;
    int childCol;
    int side;
    long long pos;
};

struct PortRef
{
    int side;
    long long pos;
    int node;
};

using Summary = vector<Component>;

// Doorway cells in each mundane 19x19 room: N, E, S, W.
static const int doorR[4] = {0, 9, 18, 9};
static const int doorC[4] = {9, 18, 9, 0};

static bool isBlank(const string &s)
{
    for (char c : s)
        if (!isspace((unsigned char)c))
            return false;
    return true;
}

static bool readNonEmptyLine(ifstream &fin, string &line)
{
    while (getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (!isBlank(line))
            return true;
    }
    return false;
}

// Build the useful boundary summary of one mundane room.
// Components containing only one doorway cannot connect two different
// external locations, so they are safely omitted.
static Summary buildBaseSummary(const array<string, SIDE> &grid)
{
    long long d[4][4];
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
            d[i][j] = INF;
    }

    for (int source = 0; source < 4; ++source)
    {
        int sr = doorR[source], sc = doorC[source];
        if (grid[sr][sc] != '.')
            continue;

        int dist[SIDE][SIDE];
        for (int r = 0; r < SIDE; ++r)
            for (int c = 0; c < SIDE; ++c)
                dist[r][c] = -1;

        queue<pair<int, int>> q;
        q.push({sr, sc});
        dist[sr][sc] = 0;

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        while (!q.empty())
        {
            pair<int, int> cur = q.front();
            q.pop();
            int r = cur.first, c = cur.second;

            for (int k = 0; k < 4; ++k)
            {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= SIDE || nc < 0 || nc >= SIDE)
                    continue;
                if (grid[nr][nc] != '.' || dist[nr][nc] != -1)
                    continue;
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }

        for (int target = 0; target < 4; ++target)
        {
            int tr = doorR[target], tc = doorC[target];
            if (dist[tr][tc] >= 0)
                d[source][target] = dist[tr][tc];
        }
    }

    Summary result;
    bool used[4] = {false, false, false, false};

    for (int i = 0; i < 4; ++i)
    {
        if (used[i])
            continue;
        vector<int> group;
        for (int j = 0; j < 4; ++j)
        {
            if (d[i][j] < INF)
                group.push_back(j);
        }
        for (int x : group)
            used[x] = true;

        if (group.size() < 2)
            continue;

        Component comp;
        int k = (int)group.size();
        comp.dist.assign(k, vector<long long>(k, INF));
        for (int a = 0; a < k; ++a)
        {
            comp.ports.push_back({group[a], 0});
            for (int b = 0; b < k; ++b)
            {
                comp.dist[a][b] = d[group[a]][group[b]];
            }
        }
        result.push_back(comp);
    }

    return result;
}

// Compose a 19x19 recursive layout from summaries of its child rooms.
// childBoundaryLen is the number of base-room doorway positions along
// one side of each child block.
static Summary composeRoom(
    int roomIndex,
    const vector<Room> &rooms,
    const array<int, 256> &indexOf,
    const vector<Summary> &childSummaries,
    long long childBoundaryLen)
{
    const array<string, SIDE> &layout = rooms[roomIndex].recursiveMap;

    vector<vector<Edge>> graph;
    vector<NodeInfo> info;
    vector<PortRef> childPorts[SIDE][SIDE];

    // Make one graph node for every retained boundary terminal of every child.
    for (int r = 0; r < SIDE; ++r)
    {
        for (int c = 0; c < SIDE; ++c)
        {
            unsigned char symbol = (unsigned char)layout[r][c];
            int childIndex = indexOf[symbol];
            if (childIndex < 0)
                continue;

            const Summary &summary = childSummaries[childIndex];
            for (const Component &comp : summary)
            {
                int k = (int)comp.ports.size();
                vector<int> ids(k);

                for (int i = 0; i < k; ++i)
                {
                    int id = (int)graph.size();
                    graph.push_back(vector<Edge>());
                    ids[i] = id;
                    info.push_back({r, c, comp.ports[i].side, comp.ports[i].pos});
                    childPorts[r][c].push_back({comp.ports[i].side, comp.ports[i].pos, id});
                }

                // The metric closure preserves all shortest distances inside this child.
                for (int i = 0; i < k; ++i)
                {
                    for (int j = i + 1; j < k; ++j)
                    {
                        long long w = comp.dist[i][j];
                        int a = ids[i], b = ids[j];
                        graph[a].push_back({b, w});
                        graph[b].push_back({a, w});
                    }
                }
            }
        }
    }

    // Join matching doorways of horizontally adjacent children.
    for (int r = 0; r < SIDE; ++r)
    {
        for (int c = 0; c + 1 < SIDE; ++c)
        {
            for (const PortRef &a : childPorts[r][c])
            {
                if (a.side != 1)
                    continue; // East
                for (const PortRef &b : childPorts[r][c + 1])
                {
                    if (b.side == 3 && b.pos == a.pos)
                    { // West
                        graph[a.node].push_back({b.node, 1});
                        graph[b.node].push_back({a.node, 1});
                    }
                }
            }
        }
    }

    // Join matching doorways of vertically adjacent children.
    for (int r = 0; r + 1 < SIDE; ++r)
    {
        for (int c = 0; c < SIDE; ++c)
        {
            for (const PortRef &a : childPorts[r][c])
            {
                if (a.side != 2)
                    continue; // South
                for (const PortRef &b : childPorts[r + 1][c])
                {
                    if (b.side == 0 && b.pos == a.pos)
                    { // North
                        graph[a.node].push_back({b.node, 1});
                        graph[b.node].push_back({a.node, 1});
                    }
                }
            }
        }
    }

    // Find connected components in the composed boundary graph.
    int n = (int)graph.size();
    vector<char> seen(n, 0);
    Summary result;

    for (int start = 0; start < n; ++start)
    {
        if (seen[start])
            continue;

        vector<int> componentNodes;
        vector<int> stack(1, start);
        seen[start] = 1;

        while (!stack.empty())
        {
            int u = stack.back();
            stack.pop_back();
            componentNodes.push_back(u);

            for (const Edge &e : graph[u])
            {
                if (!seen[e.to])
                {
                    seen[e.to] = 1;
                    stack.push_back(e.to);
                }
            }
        }

        // Keep only terminals on the outer boundary of the parent room.
        vector<int> externalNodes;
        vector<Port> externalPorts;

        for (int u : componentNodes)
        {
            const NodeInfo &z = info[u];
            int side = z.side;
            long long parentPos = -1;
            bool external = false;

            if (side == 0 && z.childRow == 0)
            { // North boundary
                external = true;
                parentPos = (long long)z.childCol * childBoundaryLen + z.pos;
            }
            else if (side == 1 && z.childCol == SIDE - 1)
            { // East
                external = true;
                parentPos = (long long)z.childRow * childBoundaryLen + z.pos;
            }
            else if (side == 2 && z.childRow == SIDE - 1)
            { // South
                external = true;
                parentPos = (long long)z.childCol * childBoundaryLen + z.pos;
            }
            else if (side == 3 && z.childCol == 0)
            { // West
                external = true;
                parentPos = (long long)z.childRow * childBoundaryLen + z.pos;
            }

            if (external)
            {
                externalNodes.push_back(u);
                externalPorts.push_back({side, parentPos});
            }
        }

        // A component with fewer than two outer terminals cannot connect
        // two different locations of the parent room.
        int k = (int)externalNodes.size();
        if (k < 2)
            continue;

        Component out;
        out.ports = externalPorts;
        out.dist.assign(k, vector<long long>(k, INF));

        // Compute exact shortest distances between the parent's outer terminals.
        for (int source = 0; source < k; ++source)
        {
            vector<long long> dist(n, INF);
            priority_queue<pair<long long, int>,
                           vector<pair<long long, int>>,
                           greater<pair<long long, int>>>
                pq;

            int src = externalNodes[source];
            dist[src] = 0;
            pq.push({0, src});

            while (!pq.empty())
            {
                pair<long long, int> cur = pq.top();
                pq.pop();
                long long du = cur.first;
                int u = cur.second;
                if (du != dist[u])
                    continue;

                for (const Edge &e : graph[u])
                {
                    long long nd = du + e.weight;
                    if (nd < dist[e.to])
                    {
                        dist[e.to] = nd;
                        pq.push({nd, e.to});
                    }
                }
            }

            for (int target = 0; target < k; ++target)
            {
                out.dist[source][target] = dist[externalNodes[target]];
            }
        }

        result.push_back(out);
    }

    return result;
}

int main()
{
    ifstream fin("input.txt");
    if (!fin)
        return 0;

    vector<Room> rooms;
    array<int, 256> indexOf;
    indexOf.fill(-1);

    string line;
    while (getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.find("Room \"") != 0)
            continue;
        if (line.size() < 8)
            return 0;

        Room room;
        room.name = line[6];

        for (int i = 0; i < SIDE; ++i)
        {
            if (!readNonEmptyLine(fin, room.recursiveMap[i]))
                return 0;
        }
        for (int i = 0; i < SIDE; ++i)
        {
            if (!readNonEmptyLine(fin, room.mundaneMap[i]))
                return 0;
        }

        if (indexOf[(unsigned char)room.name] != -1)
            return 0;
        indexOf[(unsigned char)room.name] = (int)rooms.size();
        rooms.push_back(room);
    }

    int root = indexOf[(unsigned char)'T'];
    if (root < 0 || rooms.empty())
        return 0;

    // Level 0: each room deployed in mundane mode.
    vector<Summary> current(rooms.size());
    for (int i = 0; i < (int)rooms.size(); ++i)
    {
        current[i] = buildBaseSummary(rooms[i].mundaneMap);
    }

    // The initial recursive T template is already a 19x19 grid of rooms.
    // Eight additional recursive expansions means 9 compositions total
    // before the final mundane deployment.
    long long childBoundaryLen = 1;
    for (int level = 1; level <= 9; ++level)
    {
        vector<Summary> next(rooms.size());
        for (int i = 0; i < (int)rooms.size(); ++i)
        {
            next[i] = composeRoom(i, rooms, indexOf, current, childBoundaryLen);
        }
        current.swap(next);
        childBoundaryLen *= 19;
    }

    // In the final T room, choose any doorway on the west boundary
    // and any doorway on the east boundary.
    long long answer = INF;
    const Summary &rootSummary = current[root];

    for (const Component &comp : rootSummary)
    {
        int k = (int)comp.ports.size();
        for (int i = 0; i < k; ++i)
        {
            if (comp.ports[i].side != 3)
                continue; // West
            for (int j = 0; j < k; ++j)
            {
                if (comp.ports[j].side == 1)
                { // East
                    answer = min(answer, comp.dist[i][j]);
                }
            }
        }
    }

    if (answer == INF)
        cout << -1 << '\n';
    else
        cout << answer << '\n';

    return 0;
}
