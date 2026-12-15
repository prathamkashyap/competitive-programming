#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'tastesLikeWinning' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int tastesLikeWinning(int n, int m) {
    const long long MOD = 1000000007LL;

    long long pw = 1;

    for (int i = 0; i < m; i++)
        pw = pw * 2 % MOD;

    vector<long long> f(n + 1, 0);

    f[0] = 1;
    long long ways = 1;

    for (int i = 1; i <= n; i++) {
        long long current = ways - f[i - 1];

        if (i >= 2) {
            long long term =
                (i - 1LL) * ((pw - i + 1 + MOD) % MOD) % MOD;

            current -= term * f[i - 2] % MOD;
        }

        current %= MOD;

        if (current < 0)
            current += MOD;

        f[i] = current;

        ways = ways * ((pw - i + MOD) % MOD) % MOD;
    }

    long long answer = ways - f[n];

    if (answer < 0)
        answer += MOD;

    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int result = tastesLikeWinning(n, m);

    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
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
