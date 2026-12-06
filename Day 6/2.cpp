
#include <bits/stdc++.h>
using namespace std;

// BFS: Calculate shortest distances
unordered_map<int, int> bfs(
    int start,
    unordered_map<int, unordered_set<int>> &graph)
{

    unordered_map<int, int> dist;
    queue<int> q;

    q.push(start);
    dist[start] = 0;

    while (!q.empty())
    {

        int current = q.front();
        q.pop();

        for (int next : graph[current])
        {

            if (!dist.count(next))
            {
                dist[next] = dist[current] + 1;
                q.push(next);
            }
        }
    }

    return dist;
}

// Generate 8 possible orientations
pair<int, int> transform(int x, int y, int type)
{

    switch (type)
    {
    case 0:
        return {x, y};
    case 1:
        return {-y, x};
    case 2:
        return {-x, -y};
    case 3:
        return {y, -x};
    case 4:
        return {-x, y};
    case 5:
        return {x, -y};
    case 6:
        return {y, x};
    case 7:
        return {-y, -x};
    }

    return {x, y};
}

int main()
{

    // Step 1: Read input
    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cerr << "Cannot open input.txt\n";
        return 1;
    }

    unordered_map<int, unordered_set<int>> graph;
    string line;

    // Step 2: Build undirected graph
    while (getline(fin, line))
    {

        // Remove whitespace
        line.erase(
            remove_if(line.begin(), line.end(),
                      [](unsigned char ch)
                      {
                          return isspace(ch);
                      }),
            line.end());

        if (line.empty())
            continue;

        // Remove UTF-8 BOM if present
        if (line.size() >= 3 &&
            (unsigned char)line[0] == 0xEF &&
            (unsigned char)line[1] == 0xBB &&
            (unsigned char)line[2] == 0xBF)
        {
            line.erase(0, 3);
        }

        size_t pos = line.find('-');

        if (pos == string::npos)
            continue;

        try
        {

            int from = stoi(line.substr(0, pos));

            graph[from];

            stringstream ss(line.substr(pos + 1));
            string neighbor;

            while (getline(ss, neighbor, ','))
            {

                if (neighbor.empty())
                    continue;

                int to = stoi(neighbor);

                graph[from].insert(to);
                graph[to].insert(from);
            }
        }
        catch (const exception &e)
        {
            cerr << "Invalid input line: [" << line << "]\n";
            cerr << e.what() << "\n";
            return 1;
        }
    }

    fin.close();

    if (graph.empty())
    {
        cout << "Empty graph\n";
        return 0;
    }

    // Step 3: Calculate grid size
    int n = (int)sqrt(graph.size());

    if (n * n != (int)graph.size())
    {
        cout << "Graph is not a square grid\n";
        return 0;
    }

    // Step 4: Find corner lights
    vector<int> corners;

    for (auto &p : graph)
    {

        if (p.second.size() == 2)
        {
            corners.push_back(p.first);
        }
    }

    if (corners.size() != 4)
    {
        cout << "Invalid number of corners: "
             << corners.size() << "\n";
        return 0;
    }

    // Step 5: BFS from first corner
    int cornerA = corners[0];

    unordered_map<int, int> dA = bfs(cornerA, graph);

    // Step 6: Find an adjacent corner
    int cornerB = -1;

    for (int corner : corners)
    {

        if (corner != cornerA && dA[corner] == n - 1)
        {
            cornerB = corner;
            break;
        }
    }

    if (cornerB == -1)
    {
        cout << "Could not find adjacent corner\n";
        return 0;
    }

    unordered_map<int, int> dB = bfs(cornerB, graph);

    // Step 7: Calculate temporary coordinates
    unordered_map<int, pair<int, int>> coords;

    for (auto &p : graph)
    {

        int id = p.first;

        int x = (dA[id] - dB[id] + n - 1) / 2;
        int y = dA[id] - x;

        coords[id] = {x, y};
    }

    // Step 8: Reference coordinates
    if (!coords.count(1) ||
        !coords.count(2) ||
        !coords.count(3) ||
        !coords.count(2026))
    {

        cout << "One or more required lights are missing\n";
        return 0;
    }

    pair<int, int> p1 = coords[1];
    pair<int, int> p2 = coords[2];
    pair<int, int> p3 = coords[3];
    pair<int, int> target = coords[2026];

    // Calculate distance between adjacent lights
    int gridDistance =
        abs(p1.first - p2.first) +
        abs(p1.second - p2.second);

    if (gridDistance == 0)
    {
        cout << "Invalid anchor positions\n";
        return 0;
    }

    double scale = (abs(47 - 29) + abs(30 - 59)) / (double)gridDistance;

    // Step 9: Try all 8 orientations
    for (int type = 0; type < 8; type++)
    {

        pair<int, int> a =
            transform(p1.first, p1.second, type);

        pair<int, int> b =
            transform(p2.first, p2.second, type);

        pair<int, int> c =
            transform(p3.first, p3.second, type);

        // Shift light 1 to (47, 30)
        double shiftX = 47 - a.first * scale;
        double shiftY = 30 - a.second * scale;

        // Check lights 2 and 3
        if (
            abs(b.first * scale + shiftX - 29) < 1e-9 &&
            abs(b.second * scale + shiftY - 59) < 1e-9 &&
            abs(c.first * scale + shiftX - 56) < 1e-9 &&
            abs(c.second * scale + shiftY - 35) < 1e-9)
        {

            // Step 10: Transform light 2026
            pair<int, int> result =
                transform(target.first, target.second, type);

            double finalX =
                result.first * scale + shiftX;

            double finalY =
                result.second * scale + shiftY;

            cout << "Answer: "
                 << llround(finalX) << ","
                 << llround(finalY) << "\n";

            return 0;
        }
    }

    cout << "No valid orientation found.\n";

    return 0;
}
