
#include <bits/stdc++.h>
using namespace std;

int main()
{

    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cout << "Unable to open input.txt\n";
        return 0;
    }

    string seed, line;
    int passwordStart = 0;
    int passwordLength = 0;

    // Read input
    while (getline(fin, line))
    {

        size_t pos = line.find(':');

        if (pos == string::npos)
            continue;

        string key = line.substr(0, pos);
        string value = line.substr(pos + 1);

        // Remove leading spaces
        size_t start = value.find_first_not_of(" \t");

        if (start != string::npos)
            value = value.substr(start);

        if (key == "Seed")
        {
            seed = value;
        }
        else if (key == "Password start")
        {
            passwordStart = stoi(value);
        }
        else if (key == "Password length")
        {
            passwordLength = stoi(value);
        }
    }

    fin.close();

    string s = seed;

    // Generate the string
    int k = 1;

    while ((int)s.size() <= passwordStart + passwordLength)
    {

        // Take k characters starting from the kth position
        string temp = s.substr(k - 1, k);

        // Reverse and append
        reverse(temp.begin(), temp.end());

        s += temp;

        k++;
    }

    // Extract password (Password start is 1-based)
    string answer = s.substr(passwordStart - 1, passwordLength);

    cout << "Final Answer: " << answer << "\n";

    return 0;
}
