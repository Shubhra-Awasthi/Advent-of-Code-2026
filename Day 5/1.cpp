
#include <bits/stdc++.h>
using namespace std;

struct Button
{
    string type;
    int a = 0, b = 0;
};

vector<Button> buttons;
unordered_set<long long> results;

long long applyButton(long long value, Button btn)
{

    if (btn.type == "append")
    {
        if (value == 0)
            return btn.a;

        return value * 10 + btn.a;
    }

    if (btn.type == "multiply")
        return value * btn.a;

    if (btn.type == "divide")
        return value / btn.a;

    if (btn.type == "replace")
    {
        string s = to_string(value);

        for (char &c : s)
        {
            if (c - '0' == btn.a)
                c = char('0' + btn.b);
        }

        return stoll(s);
    }

    if (btn.type == "oct")
    {
        if (value == 0)
            return 0;

        string s;

        while (value > 0)
        {
            s += char('0' + value % 8);
            value /= 8;
        }

        reverse(s.begin(), s.end());

        return stoll(s);
    }

    if (btn.type == "bksp")
        return value / 10;

    return value;
}

void dfs(long long value, int depth)
{

    if (depth == 3)
        return;

    for (Button btn : buttons)
    {
        long long nextValue = applyButton(value, btn);

        results.insert(nextValue);

        dfs(nextValue, depth + 1);
    }
}

int main()
{
    ifstream fin("input.txt");

    string s;

    while (fin >> s)
    {

        s = s.substr(1, s.size() - 2);

        Button btn;

        if (s == "oct")
        {
            btn.type = "oct";
        }
        else if (s == "bksp")
        {
            btn.type = "bksp";
        }
        else if (s[0] == '*')
        {
            btn.type = "multiply";
            btn.a = stoi(s.substr(1));
        }
        else if (s[0] == '/')
        {
            btn.type = "divide";
            btn.a = stoi(s.substr(1));
        }
        else if (s.find("->") != string::npos)
        {
            btn.type = "replace";

            int pos = s.find("->");

            btn.a = stoi(s.substr(0, pos));
            btn.b = stoi(s.substr(pos + 2));
        }
        else
        {
            btn.type = "append";
            btn.a = stoi(s);
        }

        buttons.push_back(btn);
    }

    dfs(0, 0);

    long long answer = 0;

    for (long long x : results)
        answer += x;

    cout << answer << '\n';

    return 0;
}
