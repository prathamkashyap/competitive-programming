#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'stoneGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY p as parameter.
 */
 
const long long MOD = 1000000007;
const int B = 31;

int stoneGame(vector<int> p) {
    int n = p.size();

    auto solve = [&](vector<int>& a) -> long long {
        vector<vector<int>> vx(n + 1, vector<int>(B + 1, 0));

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < B; j++) {
                vx[i][j] = vx[i - 1][j] ^ (a[i - 1] & (1 << j));
            }
        }

        vector<int> valid(B + 1, 0);
        valid[B] = 1;

        for (int i = B - 1; i >= 0; i--) {
            valid[i] = valid[i + 1] && (vx[n][i] == 0);
        }

        vector<vector<array<long long, 2>>> dp(
            n + 1, vector<array<long long, 2>>(B, {0, 0})
        );

        dp[0][0][0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < B; j++) {
                for (int b = 0; b < 2; b++) {
                    if (dp[i - 1][j][b] == 0)
                        continue;

                    for (int k = 0; k < B; k++) {
                        if (!(a[i - 1] & (1 << k)))
                            continue;

                        int small, nj, nb;

                        if (k > j) {
                            small = j;
                            nj = k;
                            nb = (vx[i - 1][k] != 0);
                        } else {
                            small = k;
                            nj = j;

                            if (k == j)
                                nb = b;
                            else
                                nb = b ^ ((a[i - 1] & (1 << j)) != 0);
                        }

                        dp[i][nj][nb] =
                            (dp[i][nj][nb] +
                             dp[i - 1][j][b] * (1LL << small)) % MOD;
                    }
                }
            }
        }

        long long res = 0;

        for (int i = B - 1; i >= 0; i--) {
            if (valid[i + 1]) {
                res = (res + dp[n][i][0]) % MOD;
            } else {
                break;
            }
        }

        return res;
    };

    vector<int> a = p;

    for (int &x : a)
        x++;

    long long ans = solve(a);

    for (int &x : a)
        x--;

    ans = (ans - solve(a) + MOD) % MOD;

    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string p_count_temp;
    getline(cin, p_count_temp);

    int p_count = stoi(ltrim(rtrim(p_count_temp)));

    string p_temp_temp;
    getline(cin, p_temp_temp);

    vector<string> p_temp = split(rtrim(p_temp_temp));

    vector<int> p(p_count);

    for (int i = 0; i < p_count; i++) {
        int p_item = stoi(p_temp[i]);

        p[i] = p_item;
    }

    int result = stoneGame(p);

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
