
#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;

map<string, int> ids;

// Assign an index to every location
int getId(const string &name)
{
    if (!ids.count(name))
    {
        ids[name] = ids.size();
    }

    return ids[name];
}

int main()
{

    ifstream fin("input.txt");

    if (!fin.is_open())
    {
        cout << "Unable to open input.txt\n";
        return 0;
    }

    vector<string> lines;
    string line;

    // Step 1: Read all instructions
    while (getline(fin, line))
    {

        if (line.empty())
            continue;

        lines.push_back(line);

        stringstream ss(line);
        string word;

        while (ss >> word)
        {

            bool isUpper = !word.empty();

            for (int i = 0; i < (int)word.size(); i++)
            {
                if (word[i] < 'A' || word[i] > 'Z')
                {
                    isUpper = false;
                    break;
                }
            }

            if (isUpper)
            {
                getId(word);
            }
        }
    }

    fin.close();

    int n = ids.size();
    int m = lines.size();

    // Augmented matrix: coefficients + X + Y
    vector<vector<double>> matrix(
        m, vector<double>(n + 2, 0.0));

    // Step 2: Convert instructions into equations
    for (int i = 0; i < m; i++)
    {

        size_t pos = lines[i].find(" is ");

        string name = lines[i].substr(0, pos);
        string rule = lines[i].substr(pos + 4);

        int a = getId(name);

        // Type 1: Direct coordinates
        if (rule.find("at ") == 0)
        {

            string xy = rule.substr(3);

            size_t comma = xy.find(',');

            matrix[i][a] = 1;

            matrix[i][n] = stod(xy.substr(0, comma));
            matrix[i][n + 1] = stod(xy.substr(comma + 1));
        }

        // Type 2: Midpoint
        else if (rule.find("between ") == 0)
        {

            string names = rule.substr(8);

            size_t andPos = names.find(" and ");

            string bName = names.substr(0, andPos);
            string cName = names.substr(andPos + 5);

            int b = getId(bName);
            int c = getId(cName);

            // 2A - B - C = 0
            matrix[i][a] += 2;
            matrix[i][b] -= 1;
            matrix[i][c] -= 1;
        }

        // Type 3: Relative coordinates
        else
        {

            size_t fromPos = rule.find(" from ");

            string offset = rule.substr(0, fromPos);
            string bName = rule.substr(fromPos + 6);

            size_t comma = offset.find(',');

            double dx = stod(offset.substr(0, comma));
            double dy = stod(offset.substr(comma + 1));

            int b = getId(bName);

            // A - B = offset
            matrix[i][a] += 1;
            matrix[i][b] -= 1;

            matrix[i][n] = dx;
            matrix[i][n + 1] = dy;
        }
    }

    // Step 3: Gaussian Elimination
    int row = 0;

    vector<int> pivotRow(n, -1);

    for (int col = 0; col < n && row < m; col++)
    {

        int pivot = row;

        for (int i = row + 1; i < m; i++)
        {

            if (abs(matrix[i][col]) >
                abs(matrix[pivot][col]))
            {

                pivot = i;
            }
        }

        if (abs(matrix[pivot][col]) < EPS)
        {
            continue;
        }

        // Swap rows
        swap(matrix[row], matrix[pivot]);

        // Normalize pivot row
        double divisor = matrix[row][col];

        for (int j = col; j < n + 2; j++)
        {
            matrix[row][j] /= divisor;
        }

        // Eliminate variable from all other rows
        for (int i = 0; i < m; i++)
        {

            if (i == row)
                continue;

            double factor = matrix[i][col];

            if (abs(factor) < EPS)
                continue;

            for (int j = col; j < n + 2; j++)
            {
                matrix[i][j] -= factor * matrix[row][j];
            }
        }

        pivotRow[col] = row;
        row++;
    }

    // Step 4: Check inconsistent equations
    for (int i = 0; i < m; i++)
    {

        bool allZero = true;

        for (int j = 0; j < n; j++)
        {

            if (abs(matrix[i][j]) > EPS)
            {
                allZero = false;
                break;
            }
        }

        if (allZero &&
            (abs(matrix[i][n]) > EPS ||
             abs(matrix[i][n + 1]) > EPS))
        {

            cout << "Inconsistent instructions.\n";
            return 0;
        }
    }

    // Step 5: Find coordinates of X
    if (!ids.count("X"))
    {
        cout << "X cannot be determined.\n";
        return 0;
    }

    int target = ids["X"];

    if (pivotRow[target] == -1)
    {
        cout << "X cannot be determined.\n";
        return 0;
    }

    int r = pivotRow[target];

    // Check whether X depends on unknown variables
    for (int j = 0; j < n; j++)
    {

        if (j != target &&
            abs(matrix[r][j]) > EPS)
        {

            cout << "X is not uniquely determined.\n";
            return 0;
        }
    }

    // Step 6: Print answer
    long long x = llround(matrix[r][n]);
    long long y = llround(matrix[r][n + 1]);

    cout << "Answer: " << x << "," << y << "\n";

    return 0;
}
