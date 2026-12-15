#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'findConnectedComponents' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts LONG_INTEGER_ARRAY d as parameter.
 */

#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
    int parent[64], sz[64];
    int components;
    vector<pair<int, int>> history;

    DSU() {
        components = 64;
        for (int i = 0; i < 64; i++) {
            parent[i] = i;
            sz[i] = 1;
        }
    }

    int find(int x) {
        while (parent[x] != x) {
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);

        history.push_back({a, b});
        parent[b] = a;
        sz[a] += sz[b];
        components--;
    }

    void rollback(int checkpoint) {
        while ((int)history.size() > checkpoint) {
            auto [a, b] = history.back();
            history.pop_back();

            sz[a] -= sz[b];
            parent[b] = b;
            components++;
        }
    }
};

int findConnectedComponents(vector<long> d) {
    int n = d.size();

    vector<vector<int>> bits(n);

    for (int i = 0; i < n; i++) {
        unsigned long long x = d[i];

        while (x) {
            int bit = __builtin_ctzll(x);
            bits[i].push_back(bit);
            x &= x - 1;
        }
    }

    DSU dsu;
    long long ans = 0;

    function<void(int)> dfs = [&](int idx) {
        if (idx == n) {
            ans += dsu.components;
            return;
        }

        dfs(idx + 1);

        int checkpoint = dsu.history.size();

        if (!bits[idx].empty()) {
            int first = bits[idx][0];

            for (int j = 1; j < (int)bits[idx].size(); j++) {
                dsu.unite(first, bits[idx][j]);
            }
        }

        dfs(idx + 1);

        dsu.rollback(checkpoint);
    };

    dfs(0);

    return static_cast<int>(ans);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string d_count_temp;
    getline(cin, d_count_temp);

    int d_count = stoi(ltrim(rtrim(d_count_temp)));

    string d_temp_temp;
    getline(cin, d_temp_temp);

    vector<string> d_temp = split(rtrim(d_temp_temp));

    vector<long> d(d_count);

    for (int i = 0; i < d_count; i++) {
        long d_item = stol(d_temp[i]);

        d[i] = d_item;
    }

    int components = findConnectedComponents(d);

    fout << components << "\n";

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
