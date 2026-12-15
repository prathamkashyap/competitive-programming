#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'twoRobots' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. 2D_INTEGER_ARRAY queries
 */

int twoRobots(int m, vector<vector<int>> queries) {
    const int INF = 1e9;

    int n = queries.size();

    /*
     * dp[pos]:
     *   The robot that executed the previous query is at 'last'.
     *   The other robot is at 'pos'.
     *
     * pos = 0 means the other robot has not executed any query yet.
     */
    vector<int> dp(m + 1, INF);

    int last = queries[0][1];

    // First query:
    // Travel to Ma is free, but Ma -> Mb costs |Ma - Mb|.
    dp[0] = abs(queries[0][0] - queries[0][1]);

    for (int i = 1; i < n; i++) {
        int a = queries[i][0];
        int b = queries[i][1];

        vector<int> ndp(m + 1, INF);

        for (int other = 0; other <= m; other++) {
            if (dp[other] == INF)
                continue;

            // The same robot handles the query.
            int costSame = abs(last - a) + abs(a - b);

            ndp[other] = min(
                ndp[other],
                dp[other] + costSame
            );

            // The other robot handles the query.
            if (other == 0) {
                // This robot is being used for the first time.
                // Travel to 'a' is free.
                int costFirst = abs(a - b);

                ndp[last] = min(
                    ndp[last],
                    dp[other] + costFirst
                );
            } else {
                // This robot has previously completed a query
                // and is currently at 'other'.
                int costOther =
                    abs(other - a) + abs(a - b);

                ndp[last] = min(
                    ndp[last],
                    dp[other] + costOther
                );
            }
        }

        dp.swap(ndp);
        last = b;
    }

    return *min_element(dp.begin(), dp.end());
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

        vector<string> first_multiple_input =
            split(rtrim(first_multiple_input_temp));

        int m = stoi(first_multiple_input[0]);
        int n = stoi(first_multiple_input[1]);

        vector<vector<int>> queries(n);

        for (int i = 0; i < n; i++) {
            queries[i].resize(2);

            string queries_row_temp_temp;
            getline(cin, queries_row_temp_temp);

            vector<string> queries_row_temp =
                split(rtrim(queries_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                queries[i][j] = stoi(queries_row_temp[j]);
            }
        }

        int result = twoRobots(m, queries);

        fout << result;

        if (t_itr != t - 1)
            fout << "\n";
    }

    fout << "\n";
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
