#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'simpleGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 *  3. INTEGER k
 */

long simpleGame(int n, int m, int k) {
    const int MOD = 1000000007;

    vector<int> nim(n + 1, 0);

    if (k == 2) {
        for (int i = 2; i <= n; i++)
            nim[i] = (i % 2 == 0);
    } else if (k == 3) {
        vector<int> seen(n + 1);

        for (int i = 2; i <= n; i++) {
            int stamp = i;

            for (int j = 1; j < i; j++) {
                int g = nim[j] ^ nim[i - j];
                if (g <= n)
                    seen[g] = stamp;
            }

            for (int a = 1; a < i; a++) {
                for (int b = 1; a + b < i; b++) {
                    int g = nim[a] ^ nim[b] ^ nim[i - a - b];
                    if (g <= n)
                        seen[g] = stamp;
                }
            }

            int g = 0;
            while (seen[g] == stamp)
                g++;

            nim[i] = g;
        }
    } else {
        for (int i = 2; i <= n; i++)
            nim[i] = i - 1;
    }

    int maxXor = n;

    vector<vector<int>> dp(m + 1, vector<int>((n + 1) * (maxXor + 1), 0));

    auto at = [&](int piles, int stones, int xr) -> int& {
        return dp[piles][stones * (maxXor + 1) + xr];
    };

    at(0, 0, 0) = 1;

    for (int piles = 0; piles < m; piles++) {
        for (int stones = 0; stones <= n; stones++) {
            for (int xr = 0; xr <= maxXor; xr++) {
                int ways = at(piles, stones, xr);
                if (!ways)
                    continue;

                for (int x = 1; stones + x <= n; x++) {
                    int nx = xr ^ nim[x];
                    at(piles + 1, stones + x, nx) =
                        (at(piles + 1, stones + x, nx) + ways) % MOD;
                }
            }
        }
    }

    long ans = 0;

    for (int xr = 1; xr <= maxXor; xr++)
        ans = (ans + at(m, n, xr)) % MOD;

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    int result = simpleGame(n, m, k);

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
