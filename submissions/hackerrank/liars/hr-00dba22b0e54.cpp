#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'liars' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY sets
 */

#include <vector>
#include <tuple>
#include <algorithm>

using namespace std;

vector<int> liars(int n, vector<vector<int>> sets) {
    using ll = long long;

    const ll INF = (1LL << 60);

    vector<tuple<int, int, ll>> edges;
    edges.reserve(2 * (n + sets.size()));

    for (int i = 0; i < n; ++i) {
        edges.emplace_back(i, i + 1, 1);
        edges.emplace_back(i + 1, i, 0);
    }

    for (const auto& s : sets) {
        int a = s[0] - 1;
        int b = s[1];
        int c = s[2];

        edges.emplace_back(a, b, c);
        edges.emplace_back(b, a, -c);
    }

    auto shortestPath = [&](int source) -> vector<ll> {
        vector<ll> dist(n + 1, INF);
        dist[source] = 0;

        for (int i = 0; i < n; ++i) {
            bool changed = false;

            for (const auto& edge : edges) {
                int u = get<0>(edge);
                int v = get<1>(edge);
                ll w = get<2>(edge);

                if (dist[u] != INF && dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    changed = true;
                }
            }

            if (!changed) {
                break;
            }
        }

        return dist;
    };

    vector<ll> fromStart = shortestPath(0);
    vector<ll> fromEnd = shortestPath(n);

    int minimumLiars = static_cast<int>(-fromEnd[0]);
    int maximumLiars = static_cast<int>(fromStart[n]);

    return {minimumLiars, maximumLiars};
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> sets(m);

    for (int i = 0; i < m; i++) {
        sets[i].resize(3);

        string sets_row_temp_temp;
        getline(cin, sets_row_temp_temp);

        vector<string> sets_row_temp = split(rtrim(sets_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int sets_row_item = stoi(sets_row_temp[j]);

            sets[i][j] = sets_row_item;
        }
    }

    vector<int> result = liars(n, sets);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
        }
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
