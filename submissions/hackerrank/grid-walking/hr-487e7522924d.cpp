#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'gridWalking' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. INTEGER_ARRAY x
 *  3. INTEGER_ARRAY D
 */

int gridWalking(int m, vector<int> x, vector<int> D) {
    const long long MOD = 1000000007LL;

    int n = x.size();

    vector<long long> fact(m + 1, 1);
    vector<long long> invFact(m + 1, 1);

    for (int i = 1; i <= m; i++)
        fact[i] = fact[i - 1] * i % MOD;

    auto modPow = [&](long long a, long long e) {
        long long res = 1;

        while (e) {
            if (e & 1)
                res = res * a % MOD;

            a = a * a % MOD;
            e >>= 1;
        }

        return res;
    };

    invFact[m] = modPow(fact[m], MOD - 2);

    for (int i = m; i >= 1; i--)
        invFact[i - 1] = invFact[i] * i % MOD;

    auto comb = [&](int a, int b) -> long long {
        if (b < 0 || b > a)
            return 0;

        return fact[a] * invFact[b] % MOD * invFact[a - b] % MOD;
    };

    vector<long long> ways(m + 1, 0);
    ways[0] = 1;

    for (int dim = 0; dim < n; dim++) {
        vector<vector<long long>> dp(m + 1,
                                     vector<long long>(D[dim] + 1, 0));

        dp[0][x[dim]] = 1;

        for (int step = 0; step < m; step++) {
            for (int pos = 1; pos <= D[dim]; pos++) {
                if (dp[step][pos] == 0)
                    continue;

                if (pos > 1)
                    dp[step + 1][pos - 1] =
                        (dp[step + 1][pos - 1] + dp[step][pos]) % MOD;

                if (pos < D[dim])
                    dp[step + 1][pos + 1] =
                        (dp[step + 1][pos + 1] + dp[step][pos]) % MOD;
            }
        }

        vector<long long> oneDim(m + 1, 0);

        for (int step = 0; step <= m; step++) {
            for (int pos = 1; pos <= D[dim]; pos++)
                oneDim[step] =
                    (oneDim[step] + dp[step][pos]) % MOD;
        }

        vector<long long> next(m + 1, 0);

        for (int used = 0; used <= m; used++) {
            if (ways[used] == 0)
                continue;

            for (int add = 0; used + add <= m; add++) {
                long long choose = comb(used + add, add);

                next[used + add] =
                    (next[used + add] +
                     ways[used] * oneDim[add] % MOD *
                     choose) % MOD;
            }
        }

        ways.swap(next);
    }

    return ways[m];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        string x_temp_temp;
        getline(cin, x_temp_temp);

        vector<string> x_temp = split(rtrim(x_temp_temp));

        vector<int> x(n);

        for (int i = 0; i < n; i++) {
            int x_item = stoi(x_temp[i]);

            x[i] = x_item;
        }

        string D_temp_temp;
        getline(cin, D_temp_temp);

        vector<string> D_temp = split(rtrim(D_temp_temp));

        vector<int> D(n);

        for (int i = 0; i < n; i++) {
            int D_item = stoi(D_temp[i]);

            D[i] = D_item;
        }

        int result = gridWalking(m, x, D);

        fout << result << "\n";
    }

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
