
#include <bits/stdc++.h>
using namespace std;

int answer = 0;

void solve(string s)
{
    int n = s.size();

    set<char> st;

    for (char c : s)
    {
        if (c != '?')
            st.insert(c);
    }

    int u = max(1, (int)st.size());

    for (int len = u; len <= n; len++)
    {

        string pattern(len, '?');

        // Construct the candidate pattern
        for (int i = 0; i < len; i++)
        {
            for (int j = i; j < n; j += len)
            {
                if (s[j] != '?')
                {
                    pattern[i] = s[j];
                    break;
                }
            }
        }

        // Validate the candidate pattern
        bool valid = true;

        for (int i = 0; i < n; i++)
        {
            if (s[i] != '?' && pattern[i % len] != '?' &&
                s[i] != pattern[i % len])
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            answer += len;
            return;
        }
    }

    answer += n;
}

int main()
{
    ifstream fin("input.txt");

    string s, line;

    while (getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        s += line;
    }

    solve(s);

    cout << answer << '\n';

    return 0;
}
