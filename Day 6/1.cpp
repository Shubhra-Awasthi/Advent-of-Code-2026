
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ifstream fin("input.txt");

    if (!fin)
    {
        cout << "Unable to open input.txt\n";
        return 0;
    }

    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> degree;
    unordered_set<int> removed;

    string line;

    // Build undirected graph
    while (getline(fin, line))
    {
        if (line.empty())
            continue;

        int pos = line.find('-');
        int u = stoi(line.substr(0, pos));

        stringstream ss(line.substr(pos + 1));
        string token;

        while (getline(ss, token, ','))
        {
            int v = stoi(token);

            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    fin.close();

    // Calculate initial degrees
    for (auto &p : adj)
    {
        degree[p.first] = p.second.size();
    }

    int remaining = adj.size();

    while (remaining > 1)
    {

        int minDegree = INT_MAX;

        // Find minimum current degree
        for (auto &p : degree)
        {
            if (!removed.count(p.first))
            {
                minDegree = min(minDegree, p.second);
            }
        }

        // Collect ALL vertices with this degree
        vector<int> batch;

        for (auto &p : degree)
        {
            if (!removed.count(p.first) &&
                p.second == minDegree)
            {
                batch.push_back(p.first);
            }
        }

        // Sort for deterministic output
        sort(batch.begin(), batch.end());

        cout << "\nRemoving batch: ";

        for (int u : batch)
        {
            cout << u << " ";
            removed.insert(u);
            remaining--;
        }

        cout << endl;

        // Update degrees ONLY after selecting the entire batch
        for (int u : batch)
        {
            for (int v : adj[u])
            {
                if (!removed.count(v))
                {
                    degree[v]--;
                }
            }
        }
    }

    // Find final remaining vertex
    for (auto &p : adj)
    {
        if (!removed.count(p.first))
        {
            cout << "\nFinal vertex: " << p.first << endl;
            break;
        }
    }

    return 0;
}
