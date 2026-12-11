
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;
using u128 = __uint128_t;

const i128 INF = (i128(1) << 120);

struct Interval
{
    i128 l, r;
};

string toString(i128 x)
{
    if (x == 0)
        return "0";

    bool neg = x < 0;
    u128 n = neg ? (u128)(-(x + 1)) + 1 : (u128)x;

    string s;
    while (n)
    {
        s.push_back(char('0' + n % 10));
        n /= 10;
    }

    if (neg)
        s.push_back('-');

    reverse(s.begin(), s.end());
    return s;
}

string toStringUnsigned(u128 n)
{
    if (n == 0)
        return "0";

    string s;
    while (n)
    {
        s.push_back(char('0' + n % 10));
        n /= 10;
    }

    reverse(s.begin(), s.end());
    return s;
}

// Merge overlapping and adjacent intervals
void normalize(vector<Interval> &v)
{

    sort(v.begin(), v.end(), [](const Interval &a, const Interval &b)
         {
        if (a.l != b.l) return a.l < b.l;
        return a.r < b.r; });

    vector<Interval> res;

    for (auto x : v)
    {
        if (res.empty() || x.l > res.back().r + 1)
        {
            res.push_back(x);
        }
        else
        {
            res.back().r = max(res.back().r, x.r);
        }
    }

    v.swap(res);
}

// Intersection of two sorted interval collections
vector<Interval> intersectIntervals(
    const vector<Interval> &a,
    const vector<Interval> &b)
{
    vector<Interval> res;

    int i = 0, j = 0;

    while (i < (int)a.size() && j < (int)b.size())
    {

        i128 l = max(a[i].l, b[j].l);
        i128 r = min(a[i].r, b[j].r);

        if (l <= r)
            res.push_back({l, r});

        if (a[i].r < b[j].r)
            i++;
        else
            j++;
    }

    return res;
}

// Get the condition's true and false domains
void getDomains(
    string cmp,
    i128 c,
    vector<Interval> &yes,
    vector<Interval> &no)
{
    if (cmp == "<")
    {
        yes = {{-INF, c - 1}};
        no = {{c, INF}};
    }
    else if (cmp == ">")
    {
        yes = {{c + 1, INF}};
        no = {{-INF, c}};
    }
    else if (cmp == "<=")
    {
        yes = {{-INF, c}};
        no = {{c + 1, INF}};
    }
    else if (cmp == ">=")
    {
        yes = {{c, INF}};
        no = {{-INF, c - 1}};
    }
    else if (cmp == "==")
    {
        yes = {{c, c}};
        no = {{-INF, c - 1}, {c + 1, INF}};
    }
    else if (cmp == "!=")
    {
        yes = {{-INF, c - 1}, {c + 1, INF}};
        no = {{c, c}};
    }
}

// Reverse the expression.
//
// Reconstructed predecessor:
// x = sign * y + offset
//
// sign =  1 : translation
// sign = -1 : reflection
vector<Interval> reverseMap(
    const vector<Interval> &current,
    int sign,
    i128 offset)
{
    vector<Interval> res;

    for (auto x : current)
    {

        if (sign == 1)
        {
            res.push_back({x.l + offset,
                           x.r + offset});
        }
        else
        {
            res.push_back({offset - x.r,
                           offset - x.l});
        }
    }

    normalize(res);
    return res;
}

int main()
{

    freopen("input.txt", "r", stdin);

    vector<string> lines;
    string line;

    while (getline(cin, line))
    {
        if (!line.empty())
            lines.push_back(line);
    }

    // Target final value
    vector<Interval> current = {{2026, 2026}};

    cout << "Target = 2026\n";
    cout << "Instructions = " << lines.size() << "\n\n";

    int step = 0;

    // Process from bottom to top
    for (int i = (int)lines.size() - 1; i >= 0; i--)
    {

        stringstream ss(lines[i]);

        string lhs, eq, first, op, second;

        ss >> lhs >> eq >> first >> op >> second;

        int sign = 1;
        i128 offset = 0;

        // Parse original operation
        if (first == "acc")
        {

            ll c = stoll(second);

            if (op == "+")
                offset = -i128(c);
            else if (op == "-")
                offset = i128(c);
            else
            {
                cerr << "Unsupported operation: " << lines[i] << "\n";
                return 1;
            }
        }
        else if (second == "acc")
        {

            ll c = stoll(first);

            if (op == "+")
            {
                offset = -i128(c);
            }
            else if (op == "-")
            {
                sign = -1;
                offset = i128(c);
            }
            else
            {
                cerr << "Unsupported operation: " << lines[i] << "\n";
                return 1;
            }
        }
        else
        {
            cerr << "Unsupported expression: " << lines[i] << "\n";
            return 1;
        }

        // Parse optional condition
        string condition, condAcc, cmp, condValue;
        bool hasCondition = false;
        i128 cond = 0;

        if (ss >> condition)
        {
            hasCondition = true;

            ss >> condAcc >> cmp >> condValue;
            cond = stoll(condValue);
        }

        // Branch 1: Operation was executed
        vector<Interval> executed =
            reverseMap(current, sign, offset);

        vector<Interval> next;

        if (hasCondition)
        {

            vector<Interval> yes, no;
            getDomains(cmp, cond, yes, no);

            executed = intersectIntervals(executed, yes);

            // Branch 2: Operation was skipped
            vector<Interval> skipped =
                intersectIntervals(current, no);

            next.insert(next.end(),
                        executed.begin(), executed.end());

            next.insert(next.end(),
                        skipped.begin(), skipped.end());
        }
        else
        {
            next = executed;
        }

        normalize(next);

        current.swap(next);

        // cout << "Reverse Step " << ++step
        //      << " | Original Step " << i + 1
        //      << " | Intervals: " << current.size()
        //      << "\n";
    }

    // Calculate number of unique integer values
    u128 total = 0;

    for (auto x : current)
    {
        total += (u128)(x.r - x.l + 1);
    }

    // cout << "\n========== FINAL RESULTS ==========\n";

    cout << "Unique initial values: "
         << toStringUnsigned(total) << "\n";

    // cout << "Number of intervals: "
    //      << current.size() << "\n\n";

    // cout << "Possible initial values (compressed):\n";

    // for (auto x : current) {

    //     if (x.l == x.r)
    //         cout << toString(x.l) << "\n";
    //     else
    //         cout << "[" << toString(x.l)
    //              << ", " << toString(x.r) << "]\n";
    // }

    // // Print every individual value if the result is manageable
    // const u128 PRINT_LIMIT = 100000;

    // if (total <= PRINT_LIMIT) {

    //     cout << "\nAll individual values:\n";

    //     for (auto x : current) {
    //         for (i128 val = x.l; val <= x.r; val++) {
    //             cout << toString(val) << "\n";
    //         }
    //     }
    // }

    return 0;
}
