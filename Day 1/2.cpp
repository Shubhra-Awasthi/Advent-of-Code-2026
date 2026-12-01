
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cout << "Unable to open input.txt" << endl;
        return 1;
    }

    map<int, int> freq;
    int x;

    // Read input from file
    while (fin >> x)
    {
        freq[x]++;
    }

    fin.close();

    // Store {frequency, element}
    vector<pair<int, int>> v;

    for (map<int, int>::iterator it = freq.begin(); it != freq.end(); ++it)
    {
        v.push_back(make_pair(it->second, it->first));
    }

    // Sort by frequency (descending), then element (descending)
    sort(v.begin(), v.end(), greater<pair<int, int>>());

    long long ans = 1;

    cout << "Least 3 elements:\n";

    for (int i = v.size() - 1; i > v.size() - 4; i--)
    {
        cout << v[i].second << " -> Frequency: "
             << v[i].first << "\n";

        ans *= v[i].second;
    }

    cout << "Final Product: " << ans << endl;

    return 0;
}
