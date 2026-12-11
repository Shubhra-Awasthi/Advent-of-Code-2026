
#include <bits/stdc++.h>
using namespace std;

int main()
{
    freopen("input.txt", "r", stdin);

    long long acc = 2026;
    string line;
    int step = 0;

    cout << "Initial acc = " << acc << "\n\n";

    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);

        string lhs, eq, first, op, second;
        ss >> lhs >> eq >> first >> op >> second;

        bool valid = true;

        string condition, condAcc, cmp, condValue;
        if (ss >> condition)
        {
            ss >> condAcc >> cmp >> condValue;

            long long v = stoll(condValue);

            if (cmp == "<")
                valid = acc < v;
            else if (cmp == ">")
                valid = acc > v;
            else if (cmp == "<=")
                valid = acc <= v;
            else if (cmp == ">=")
                valid = acc >= v;
            else if (cmp == "==")
                valid = acc == v;
            else if (cmp == "!=")
                valid = acc != v;
        }

        long long old = acc;

        if (valid)
        {
            if (first == "acc" && second == "acc")
            {
                // Both operands are acc: no change for + or -
            }
            else if (first == "acc")
            {
                long long v = stoll(second);

                if (op == "+")
                    acc += v;
                else if (op == "-")
                    acc -= v;
                else if (op == "*")
                    acc *= v;
                else if (op == "/" && v != 0 && acc % v == 0)
                    acc /= v;
            }
            else if (second == "acc")
            {
                long long v = stoll(first);

                if (op == "+")
                    acc = v + acc;
                else if (op == "-")
                    acc = v - acc;
                else if (op == "*")
                    acc = v * acc;
                else if (op == "/" && acc != 0 && v % acc == 0)
                    acc = v / acc;
            }
        }

        cout << "Step " << ++step << ": "
             << old << " -> " << acc
             << (valid ? " (executed)" : " (skipped)")
             << "\n";
    }

    cout << "\nFinal acc = " << acc << "\n";

    return 0;
}
