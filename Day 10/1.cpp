
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll INF = 1e15;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

// BFS from one robot
vector<int> bfs(vector<string> &grid, pair<int, int> src,
                vector<pair<int, int>> &shelters)
{

    int n = grid.size();
    int m = grid[0].size();

    vector<vector<int>> dist(n, vector<int>(m, -1));

    queue<pair<int, int>> q;

    q.push(src);
    dist[src.first][src.second] = 0;

    while (!q.empty())
    {
        pair<int, int> p = q.front();
        q.pop();

        int x = p.first;
        int y = p.second;

        for (int k = 0; k < 4; k++)
        {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || ny < 0 || nx >= n || ny >= m)
                continue;

            if (grid[nx][ny] == '#')
                continue;

            if (dist[nx][ny] != -1)
                continue;

            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }

    vector<int> result;

    for (auto s : shelters)
    {
        result.push_back(dist[s.first][s.second]);
    }

    return result;
}

// Hungarian Algorithm
// n <= m
ll hungarian(vector<vector<ll>> &cost)
{

    int n = cost.size();
    int m = cost[0].size();

    vector<ll> u(n + 1, 0), v(m + 1, 0);

    vector<int> p(m + 1, 0), way(m + 1, 0);

    for (int i = 1; i <= n; i++)
    {

        p[0] = i;

        int j0 = 0;

        vector<ll> minv(m + 1, INF);
        vector<bool> used(m + 1, false);

        do
        {
            used[j0] = true;

            int i0 = p[j0];
            ll delta = INF;
            int j1 = 0;

            for (int j = 1; j <= m; j++)
            {

                if (!used[j])
                {

                    ll cur = cost[i0 - 1][j - 1] - u[i0] - v[j];

                    if (cur < minv[j])
                    {
                        minv[j] = cur;
                        way[j] = j0;
                    }

                    if (minv[j] < delta)
                    {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }

            for (int j = 0; j <= m; j++)
            {

                if (used[j])
                {
                    u[p[j]] += delta;
                    v[j] -= delta;
                }
                else
                {
                    minv[j] -= delta;
                }
            }

            j0 = j1;

        } while (p[j0] != 0);

        do
        {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;

        } while (j0 != 0);
    }

    ll ans = 0;

    for (int j = 1; j <= m; j++)
    {
        if (p[j] != 0)
        {
            if (cost[p[j] - 1][j - 1] >= INF / 2)
                return -1;

            ans += cost[p[j] - 1][j - 1];
        }
    }

    return ans;
}

ll solve(vector<string> &grid)
{

    vector<pair<int, int>> robots, shelters;

    int n = grid.size();
    int m = grid[0].size();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {

            if (grid[i][j] == '@')
                robots.push_back({i, j});

            else if (grid[i][j] == 'S')
                shelters.push_back({i, j});
        }
    }

    int R = robots.size();
    int S = shelters.size();

    if (R == 0)
        return 1;

    if (R > S)
        return -1;

    vector<vector<ll>> cost(R, vector<ll>(S));

    // Build distance matrix
    for (int i = 0; i < R; i++)
    {

        vector<int> d = bfs(grid, robots[i], shelters);

        for (int j = 0; j < S; j++)
        {

            if (d[j] == -1)
                cost[i][j] = INF;
            else
                cost[i][j] = d[j];
        }
    }

    return hungarian(cost);
}

// Print __int128
void print128(__int128 x)
{

    if (x == 0)
    {
        cout << 0;
        return;
    }

    if (x < 0)
    {
        cout << "-";
        x = -x;
    }

    string s;

    while (x > 0)
    {
        s.push_back('0' + x % 10);
        x /= 10;
    }

    reverse(s.begin(), s.end());
    cout << s;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cerr << "Cannot open input.txt\n";
        return 1;
    }

    vector<string> grid;
    string line;

    __int128 answer = 1;

    while (getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
        {
            if (!grid.empty())
            {
                ll res = solve(grid);

                if (res == -1)
                {
                    cout << "No valid assignment\n";
                    return 0;
                }

                answer *= res;
                grid.clear();
            }
        }
        else
        {
            grid.push_back(line);
        }
    }

    // Process the last region
    if (!grid.empty())
    {
        ll res = solve(grid);

        if (res == -1)
        {
            cout << "No valid assignment\n";
            return 0;
        }

        answer *= res;
    }

    cout << "Final Answer: ";
    print128(answer);
    cout << '\n';

    fin.close();

    return 0;
}