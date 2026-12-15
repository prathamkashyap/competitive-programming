#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'kingdomDivision' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY roads
 */

long long kingdomDivision(int n, vector<vector<int>> roads) {
    const long long MOD = 1000000007LL;

    vector<vector<int>> adj(n + 1);

    for (auto &road : roads) {
        int u = road[0];
        int v = road[1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<array<long long, 2>> dp(n + 1);

    function<void(int, int)> dfs = [&](int u, int parent) {
        long long total = 1;
        long long allDifferent = 1;

        for (int v : adj[u]) {
            if (v == parent)
                continue;

            dfs(v, u);

            total = total * ((dp[v][0] + dp[v][1]) % MOD) % MOD;
            allDifferent = allDifferent * dp[v][1] % MOD;
        }

        dp[u][0] = total;
        dp[u][1] = (total - allDifferent + MOD) % MOD;
    };

    dfs(1, 0);

    long long total = 1;
    long long allDifferent = 1;

    for (int v : adj[1]) {
        total = total * ((dp[v][0] + dp[v][1]) % MOD) % MOD;
        allDifferent = allDifferent * dp[v][1] % MOD;
    }

    long long answer = (total - allDifferent + MOD) % MOD;

    return (2 * answer) % MOD;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> roads(n - 1);

    for (int i = 0; i < n - 1; i++) {
        roads[i].resize(2);

        string roads_row_temp_temp;
        getline(cin, roads_row_temp_temp);

        vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int roads_row_item = stoi(roads_row_temp[j]);

            roads[i][j] = roads_row_item;
        }
    }

    int result = kingdomDivision(n, roads);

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
