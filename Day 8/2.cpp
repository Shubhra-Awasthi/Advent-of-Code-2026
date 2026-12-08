
#include <bits/stdc++.h>
using namespace std;

string seed;
unordered_map<long long, char> memo;

// Returns the character at a zero-based position
char getChar(long long pos)
{

    // Character belongs to original seed
    if (pos < (long long)seed.size())
    {
        return seed[pos];
    }

    // Already calculated
    if (memo.count(pos))
    {
        return memo[pos];
    }

    long long n = seed.size();

    // Find the smallest step k such that:
    // n + k*(k+1)/2 > pos

    long long low = 1, high = 1;

    while (n + high * (high + 1) / 2 <= pos)
    {
        high *= 2;
    }

    while (low < high)
    {

        long long mid = low + (high - low) / 2;

        if (n + mid * (mid + 1) / 2 > pos)
        {
            high = mid;
        }
        else
        {
            low = mid + 1;
        }
    }

    long long k = low;

    // Starting index of the block appended in step k
    long long blockStart = n + k * (k - 1) / 2;

    // Position inside the appended block
    long long offset = pos - blockStart;

    // Since the appended substring was reversed,
    // map this character to its original position
    long long sourceIndex = 2 * k - 2 - offset;

    // Recursively retrieve the character
    char ans = getChar(sourceIndex);

    memo[pos] = ans;

    return ans;
}

int main()
{

    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cout << "Unable to open input.txt\n";
        return 0;
    }

    string line;
    long long passwordStart = 0;
    int passwordLength = 0;

    while (getline(fin, line))
    {

        if (line.empty())
            continue;

        // Remove UTF-8 BOM if present
        if (line.size() >= 3 &&
            (unsigned char)line[0] == 0xEF &&
            (unsigned char)line[1] == 0xBB &&
            (unsigned char)line[2] == 0xBF)
        {

            line.erase(0, 3);
        }

        size_t pos = line.find(':');

        if (pos == string::npos)
            continue;

        string key = line.substr(0, pos);
        string value = line.substr(pos + 1);

        // Trim spaces
        size_t first = value.find_first_not_of(" \t");
        if (first != string::npos)
        {
            value = value.substr(first);
        }

        if (key == "Seed")
        {
            seed = value;
        }
        else if (key == "Password start")
        {
            passwordStart = stoll(value);
        }
        else if (key == "Password length")
        {
            passwordLength = stoi(value);
        }
    }

    fin.close();

    if (seed.empty() || passwordStart < 1 ||
        passwordLength <= 0)
    {

        cout << "Invalid input\n";
        return 0;
    }

    // Part 2: Increase starting position
    passwordStart += 100000000000000LL;

    string answer;

    // Retrieve only the required characters
    for (int i = 0; i < passwordLength; i++)
    {

        long long index = passwordStart - 1 + i;

        answer += getChar(index);
    }

    cout << "Answer: " << answer << "\n";

    return 0;
}
