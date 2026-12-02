
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ifstream fin("input.txt");

    string s;
    fin >> s;

    string pattern = "ROYGBV";

    int pos = 0;
    long long ans = 0;

    for (char c : s)
    {
        int target = pattern.find(toupper(c));

        int d = (target - pos + 6) % 6;

        if (d == 0)
            d = 6;

        ans += d;
        pos = target;
    }

    cout << ans << '\n';

    return 0;
}
