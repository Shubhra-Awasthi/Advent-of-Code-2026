
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ifstream fin("input.txt");

    string s;
    fin >> s;

    cout << (long long)s.size() * 6 - 5 << '\n';

    return 0;
}
