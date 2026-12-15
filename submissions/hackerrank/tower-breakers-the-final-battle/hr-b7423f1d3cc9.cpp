#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'towerBreakers' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts LONG_INTEGER n as parameter.
 */

int towerBreakers(long n) {
    static vector<unsigned long long> dp(4, 0);
    static bool initialized = false;

    if (!initialized) {
        dp[0] = 0;
        dp[1] = 0;
        dp[2] = 0;
        dp[3] = 0;

        for (int x = 4; ; x++) {
            unsigned long long ways = 0;

            for (long long k = 1; k * k <= x; k++) {
                int y = x - k * k;
                ways += (y < 4 ? 1 : dp[y]);

                if (ways > 1000000000000000000ULL) {
                    ways = 1000000000000000001ULL;
                    break;
                }
            }

            dp.push_back(ways);

            if (ways > 1000000000000000000ULL)
                break;
        }

        initialized = true;
    }

    int ans = 1;

    while (ans < (int)dp.size() && dp[ans] < (unsigned long long)n)
        ans++;

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        long n = stol(ltrim(rtrim(n_temp)));

        int result = towerBreakers(n);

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
