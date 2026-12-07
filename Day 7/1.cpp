
#include <bits/stdc++.h>
using namespace std;

struct Point
{
    double x, y;
};

struct Node
{
    int type;
    Point pos;
    string p1, p2;
    double dx, dy;
};

unordered_map<string, Node> graph;
unordered_map<string, Point> memo;

Point dfs(string name)
{

    if (memo.count(name))
        return memo[name];

    Node node = graph.at(name);
    Point ans;

    if (node.type == 1)
    {
        ans = node.pos;
    }
    else if (node.type == 2)
    {
        Point p = dfs(node.p1);

        ans.x = p.x + node.dx;
        ans.y = p.y + node.dy;
    }
    else
    {
        Point a = dfs(node.p1);
        Point b = dfs(node.p2);

        ans.x = (a.x + b.x) / 2.0;
        ans.y = (a.y + b.y) / 2.0;
    }

    return memo[name] = ans;
}

int main()
{

    ifstream fin("input.txt");

    if (!fin)
    {
        cout << "Unable to open input.txt\n";
        return 0;
    }

    string line;

    while (getline(fin, line))
    {

        if (line.empty())
            continue;

        string name, is, third;
        stringstream ss(line);

        ss >> name >> is >> third;

        Node node;

        if (third == "at")
        {

            node.type = 1;

            string coordinates;
            ss >> coordinates;

            size_t comma = coordinates.find(',');

            node.pos.x = stod(coordinates.substr(0, comma));
            node.pos.y = stod(coordinates.substr(comma + 1));
        }
        else if (third == "between")
        {

            node.type = 3;

            string andWord;
            ss >> node.p1 >> andWord >> node.p2;
        }
        else
        {

            node.type = 2;

            size_t comma = third.find(',');

            node.dx = stod(third.substr(0, comma));
            node.dy = stod(third.substr(comma + 1));

            string fromWord;
            ss >> fromWord >> node.p1;
        }

        graph[name] = node;
    }

    fin.close();

    try
    {
        Point ans = dfs("SHOVEL");

        cout << fixed << setprecision(0);
        cout << ans.x << "," << ans.y << "\n";
    }
    catch (const exception &e)
    {
        cout << "Error: " << e.what() << "\n";
    }

    return 0;
}
