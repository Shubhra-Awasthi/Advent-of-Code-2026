
#include <bits/stdc++.h>
using namespace std;

int answer = 0;

void solve(string s)
{
    set<char> st;

    for (char c : s)
    {
        if (c != '?')
            st.insert(c);
    }

    int u = st.size();
    int n = s.size();

    for (int len = max(1, u); len <= 8; len++)
    {

        string pattern(len, '?');

        // Construct the candidate repeating pattern
        for (int i = 0; i < len && i < n; i++)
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

    answer += 8;
}

int main()
{
    ifstream fin("input.txt");

    string s;

    while (getline(fin, s))
    {
        if (!s.empty() && s.back() == '\r')
            s.pop_back();

        if (!s.empty())
            solve(s);
    }

    cout << answer << '\n';

    return 0;
}
