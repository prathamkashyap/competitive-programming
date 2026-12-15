#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

int n, k;
unordered_map<unsigned long long, double> memo;

int removeBit(int mask, int pos) {
    return (mask & ((1 << pos) - 1)) |
           ((mask >> (pos + 1)) << pos);
}

int reverseBits(int mask, int len) {
    int result = 0;

    for (int i = 0; i < len; i++) {
        if (mask & (1 << i))
            result |= 1 << (len - 1 - i);
    }

    return result;
}

double solve(int mask, int len) {
    if (len <= n - k)
        return 0.0;

    int rev = reverseBits(mask, len);

    if (rev < mask)
        mask = rev;

    unsigned long long key =
        ((unsigned long long)1 << len) | (unsigned int)mask;

    auto it = memo.find(key);

    if (it != memo.end())
        return it->second;

    double result = 0.0;

    for (int i = 0; i < (len + 1) / 2; i++) {
        int j = len - 1 - i;

        double left =
            solve(removeBit(mask, i), len - 1) +
            ((mask >> i) & 1);

        double right =
            solve(removeBit(mask, j), len - 1) +
            ((mask >> j) & 1);

        double best = max(left, right);

        if (i == j)
            result += best;
        else
            result += 2.0 * best;
    }

    result /= len;

    memo[key] = result;

    return result;
}

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input =
        split(rtrim(first_multiple_input_temp));

    n = stoi(first_multiple_input[0]);
    k = stoi(first_multiple_input[1]);

    string balls;
    getline(cin, balls);

    int mask = 0;

    for (int i = 0; i < n; i++) {
        if (balls[i] == 'W')
            mask |= (1 << i);
    }

    memo.reserve(1000000);
    memo.max_load_factor(0.7);

    cout << fixed << setprecision(10) << solve(mask, n) << '\n';

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(
            s.begin(),
            s.end(),
            not1(ptr_fun<int, int>(isspace))
        )
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(
            s.rbegin(),
            s.rend(),
            not1(ptr_fun<int, int>(isspace))
        ).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
