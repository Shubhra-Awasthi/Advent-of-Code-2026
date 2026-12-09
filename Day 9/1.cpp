
#include <bits/stdc++.h>
using namespace std;

// Directions: UP, RIGHT, DOWN, LEFT
// Bit positions: 0, 1, 2, 3

int H, W;

vector<string> board;

// Horizontal edge: (r,c) <-> (r,c+1)
// Vertical edge:   (r,c) <-> (r+1,c)
//
// -1 = unknown, 0 = disconnected, 1 = connected

vector<vector<int>> horEdge;
vector<vector<int>> verEdge;

int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

// Get connections of an already known tile
array<int, 4> getConnections(char ch)
{

    if (ch == '|')
        return {{1, 0, 1, 0}};

    if (ch == '-')
        return {{0, 1, 0, 1}};

    if (ch == 'F')
        return {{0, 1, 1, 0}};

    if (ch == '7')
        return {{0, 0, 1, 1}};

    if (ch == 'L')
        return {{1, 1, 0, 0}};

    if (ch == 'J')
        return {{1, 0, 0, 1}};

    return {{0, 0, 0, 0}};
}

// Set an edge to connected or disconnected
bool setEdge(int r, int c, int d, int val)
{

    int &edge = horEdge[0][0]; // Replaced below

    if (d == 0)
    { // UP

        if (r == 0)
            return val == 0;

        int &e = verEdge[r - 1][c];

        if (e != -1 && e != val)
            return false;

        e = val;
    }
    else if (d == 1)
    { // RIGHT

        if (c == W - 1)
            return val == 0;

        int &e = horEdge[r][c];

        if (e != -1 && e != val)
            return false;

        e = val;
    }
    else if (d == 2)
    { // DOWN

        if (r == H - 1)
            return val == 0;

        int &e = verEdge[r][c];

        if (e != -1 && e != val)
            return false;

        e = val;
    }
    else
    { // LEFT

        if (c == 0)
            return val == 0;

        int &e = horEdge[r][c - 1];

        if (e != -1 && e != val)
            return false;

        e = val;
    }

    return true;
}

// Get the state of an edge
int getEdge(int r, int c, int d)
{

    if (d == 0)
    {
        if (r == 0)
            return 0;
        return verEdge[r - 1][c];
    }

    if (d == 1)
    {
        if (c == W - 1)
            return 0;
        return horEdge[r][c];
    }

    if (d == 2)
    {
        if (r == H - 1)
            return 0;
        return verEdge[r][c];
    }

    if (c == 0)
        return 0;
    return horEdge[r][c - 1];
}

// Convert two connected directions into a tile
char getTile(int mask)
{

    if (mask == 5)
        return '|'; // UP + DOWN
    if (mask == 10)
        return '-'; // RIGHT + LEFT
    if (mask == 6)
        return 'F'; // RIGHT + DOWN
    if (mask == 12)
        return '7'; // DOWN + LEFT
    if (mask == 3)
        return 'L'; // UP + RIGHT
    if (mask == 9)
        return 'J'; // UP + LEFT

    return '.';
}

// Base printing time
long long getCost(char ch)
{

    if (ch == '|')
        return 2;
    if (ch == '-')
        return 3;
    if (ch == 'F')
        return 5;
    if (ch == '7')
        return 7;
    if (ch == 'L')
        return 11;
    if (ch == 'J')
        return 13;

    return 0;
}

int main()
{

    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cout << "Unable to open input.txt\n";
        return 0;
    }

    string line;

    while (getline(fin, line))
    {

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (!line.empty())
            board.push_back(line);
    }

    fin.close();

    if (board.empty())
    {
        cout << "Empty input\n";
        return 0;
    }

    H = board.size();
    W = board[0].size();

    for (int r = 0; r < H; r++)
    {
        if ((int)board[r].size() != W)
        {
            cout << "Invalid grid dimensions\n";
            return 0;
        }
    }

    // Initially all edges are unknown
    horEdge.assign(H, vector<int>(max(0, W - 1), -1));
    verEdge.assign(max(0, H - 1), vector<int>(W, -1));

    // STEP 1: Apply constraints from known tiles and obstructions

    for (int r = 0; r < H; r++)
    {

        for (int c = 0; c < W; c++)
        {

            char ch = board[r][c];

            if (ch == '.')
                continue;

            array<int, 4> connections;

            if (ch == '#')
            {
                connections = {{0, 0, 0, 0}};
            }
            else
            {
                connections = getConnections(ch);
            }

            for (int d = 0; d < 4; d++)
            {

                if (!setEdge(r, c, d, connections[d]))
                {

                    cout << "Inconsistent board\n";
                    return 0;
                }
            }
        }
    }

    // STEP 2: Constraint propagation using a queue

    queue<pair<int, int>> q;

    for (int r = 0; r < H; r++)
    {
        for (int c = 0; c < W; c++)
        {

            if (board[r][c] != '#')
                q.push({r, c});
        }
    }

    while (!q.empty())
    {

        pair<int, int> curr = q.front();
        q.pop();

        int r = curr.first;
        int c = curr.second;

        if (board[r][c] == '#')
            continue;

        int connected = 0;
        int unknown = 0;

        int state[4];

        for (int d = 0; d < 4; d++)
        {

            state[d] = getEdge(r, c, d);

            if (state[d] == 1)
                connected++;

            else if (state[d] == -1)
                unknown++;
        }

        // Contradiction checks
        if (connected > 2 ||
            connected + unknown < 2)
        {

            cout << "Inconsistent board\n";
            return 0;
        }

        int force = -1;

        // Already have two connections
        if (connected == 2)
        {
            force = 0;
        }

        // Every remaining possible edge is mandatory
        else if (connected + unknown == 2)
        {
            force = 1;
        }

        if (force == -1)
            continue;

        // Apply forced edge values
        for (int d = 0; d < 4; d++)
        {

            if (state[d] != -1)
                continue;

            if (!setEdge(r, c, d, force))
            {
                cout << "Inconsistent board\n";
                return 0;
            }

            // Reconsider the neighbouring cell
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr >= 0 && nr < H &&
                nc >= 0 && nc < W)
            {

                q.push({nr, nc});
            }
        }
    }

    // STEP 3: Determine all uniquely identified tiles

    for (int r = 0; r < H; r++)
    {

        for (int c = 0; c < W; c++)
        {

            if (board[r][c] != '.')
                continue;

            int mask = 0;
            bool unresolved = false;

            for (int d = 0; d < 4; d++)
            {

                int state = getEdge(r, c, d);

                if (state == 1)
                    mask |= (1 << d);

                else if (state == -1)
                    unresolved = true;
            }

            if (!unresolved)
            {
                board[r][c] = getTile(mask);
            }
        }
    }

    // STEP 4: Calculate total printing time

    long long answer = 0;

    for (int r = 0; r < H; r++)
    {

        for (int c = 0; c < W; c++)
        {

            char ch = board[r][c];

            long long base = getCost(ch);

            if (base == 0)
                continue;

            long long positionFactor =
                1LL + r + 1000LL * c;

            answer += base * positionFactor;
        }
    }

    // STEP 5: Print repaired board and answer

    // cout << "Repaired board:\n";

    // for (int r = 0; r < H; r++)
    // {
    //     cout << board[r] << "\n";
    // }

    cout << "\nAnswer: " << answer << "\n";

    return 0;
}
