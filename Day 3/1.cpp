
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ifstream fin("input.txt");

    vector<string> grid;
    string line;

    while (getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (!line.empty())
            grid.push_back(line);
    }

    int n = grid.size();
    int m = grid[0].size();

    // Store column indexes of all hashtags row-wise
    vector<vector<int>> trees(n);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == '#')
                trees[i].push_back(j);
        }
    }

    int ans = 0;

    // Check every pair of hashtags in the same row
    for (int i = 0; i < n; i++)
    {
        int sz = trees[i].size();

        for (int j = 0; j < sz; j++)
        {
            for (int k = j + 1; k < sz; k++)
            {

                int d = trees[i][k] - trees[i][j];

                int bottomRow = i + d;

                if (bottomRow >= n)
                    continue;

                if (grid[bottomRow][trees[i][j]] == '#' &&
                    grid[bottomRow][trees[i][k]] == '#')
                {
                    ans++;
                }
            }
        }
    }

    cout << ans << '\n';

    return 0;
}
