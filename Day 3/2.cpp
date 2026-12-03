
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

    // Store all hashtag coordinates
    vector<pair<int, int>> trees;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == '#')
                trees.push_back({i, j});
        }
    }

    int sz = trees.size();

    // Store unique squares to avoid duplicate counting
    set<vector<pair<int, int>>> squares;

    // Select every possible pair of hashtags
    for (int i = 0; i < sz; i++)
    {
        int x1 = trees[i].first;
        int y1 = trees[i].second;

        for (int j = i + 1; j < sz; j++)
        {
            int x2 = trees[j].first;
            int y2 = trees[j].second;

            int dx = x2 - x1;
            int dy = y2 - y1;

            // Check both rotation directions
            for (int sign = -1; sign <= 1; sign += 2)
            {

                int x3 = x1 + sign * dy;
                int y3 = y1 - sign * dx;

                int x4 = x2 + sign * dy;
                int y4 = y2 - sign * dx;

                // Check boundaries
                if (x3 < 0 || x3 >= n ||
                    y3 < 0 || y3 >= m ||
                    x4 < 0 || x4 >= n ||
                    y4 < 0 || y4 >= m)
                {
                    continue;
                }

                // Check whether remaining corners exist
                if (grid[x3][y3] == '#' &&
                    grid[x4][y4] == '#')
                {

                    vector<pair<int, int>> corners = {
                        {x1, y1},
                        {x2, y2},
                        {x3, y3},
                        {x4, y4}};

                    sort(corners.begin(), corners.end());

                    squares.insert(corners);
                }
            }
        }
    }

    cout << squares.size() << '\n';

    return 0;
}
