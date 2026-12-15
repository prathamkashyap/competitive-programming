#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'jennysSubtrees' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER r
 *  3. 2D_INTEGER_ARRAY edges
 */

int jennysSubtrees(int n, int r, vector<vector<int>> edges) {
    vector<vector<int>> graph(n);

    for (const auto &e : edges) {
        int u = e[0] - 1;
        int v = e[1] - 1;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    using ULL = unsigned long long;
    using Hash = pair<ULL, ULL>;

    struct PairHash {
        size_t operator()(const Hash &p) const {
            ULL x = p.first;
            ULL y = p.second;

            x ^= x >> 30;
            x *= 0xbf58476d1ce4e5b9ULL;
            x ^= x >> 27;
            x *= 0x94d049bb133111ebULL;
            x ^= x >> 31;

            y ^= y >> 30;
            y *= 0xbf58476d1ce4e5b9ULL;
            y ^= y >> 27;
            y *= 0x94d049bb133111ebULL;
            y ^= y >> 31;

            return (size_t)(x ^ (y + 0x9e3779b97f4a7c15ULL + (x << 6) + (x >> 2)));
        }
    };

    auto mix = [](ULL x) -> ULL {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    };

    vector<int> mark(n, -1);
    vector<int> nodes;
    nodes.reserve(n);

    unordered_set<Hash, PairHash> shapes;
    shapes.reserve(n * 2);

    for (int center = 0; center < n; center++) {
        nodes.clear();

        // Collect all nodes within distance r from 'center'.
        queue<tuple<int, int, int>> q;
        q.push({center, -1, 0});
        mark[center] = center;
        nodes.push_back(center);

        while (!q.empty()) {
            auto [u, parent, dist] = q.front();
            q.pop();

            if (dist == r)
                continue;

            for (int v : graph[u]) {
                if (v == parent)
                    continue;

                if (mark[v] == center)
                    continue;

                mark[v] = center;
                nodes.push_back(v);
                q.push({v, u, dist + 1});
            }
        }

        // Find one endpoint of the diameter of this induced tree.
        auto farthest = [&](int start, vector<int> *parentOut) {
            int far = start;
            int bestDist = 0;

            queue<pair<int, int>> qq;
            qq.push({start, -1});

            vector<int> dist(n, -1);
            dist[start] = 0;

            if (parentOut)
                (*parentOut)[start] = -1;

            while (!qq.empty()) {
                auto [u, p] = qq.front();
                qq.pop();

                if (dist[u] > bestDist) {
                    bestDist = dist[u];
                    far = u;
                }

                for (int v : graph[u]) {
                    if (mark[v] != center || v == p)
                        continue;

                    if (dist[v] != -1)
                        continue;

                    dist[v] = dist[u] + 1;

                    if (parentOut)
                        (*parentOut)[v] = u;

                    qq.push({v, u});
                }
            }

            return far;
        };

        int a = farthest(center, nullptr);

        vector<int> parent(n, -2);
        int b = farthest(a, &parent);

        // Recover diameter path and therefore tree center(s).
        vector<int> path;
        int cur = b;

        while (cur != -1) {
            path.push_back(cur);
            cur = parent[cur];
        }

        int c1, c2 = -1;

        if (path.size() % 2 == 1) {
            c1 = path[path.size() / 2];
        } else {
            c1 = path[path.size() / 2 - 1];
            c2 = path[path.size() / 2];
        }

        function<Hash(int, int)> rootedHash =
            [&](int u, int p) -> Hash {
                vector<Hash> childHashes;

                for (int v : graph[u]) {
                    if (v == p || mark[v] != center)
                        continue;

                    childHashes.push_back(rootedHash(v, u));
                }

                sort(childHashes.begin(), childHashes.end());

                ULL h1 = 1469598103934665603ULL;
                ULL h2 = 1099511628211ULL;

                for (const auto &h : childHashes) {
                    h1 = mix(h1 ^ h.first);
                    h1 = mix(h1 ^ 0x517cc1b727220a95ULL);

                    h2 = mix(h2 ^ h.second);
                    h2 = mix(h2 ^ 0x6eed0e9da4d94a4fULL);
                }

                h1 = mix(h1 ^ (ULL)childHashes.size());
                h2 = mix(h2 ^ ((ULL)childHashes.size() << 1));

                return {h1, h2};
            };

        Hash finalHash;

        if (c2 == -1) {
            finalHash = rootedHash(c1, -1);
        } else {
            Hash h1 = rootedHash(c1, c2);
            Hash h2 = rootedHash(c2, c1);

            if (h2 < h1)
                swap(h1, h2);

            ULL x = mix(h1.first ^ (h2.first + 0x123456789abcdefULL));
            ULL y = mix(h1.second ^ (h2.second + 0xfedcba987654321ULL));

            finalHash = {x, y};
        }

        shapes.insert(finalHash);
    }

    return (int)shapes.size();
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int r = stoi(first_multiple_input[1]);

    vector<vector<int>> edges(n - 1);

    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    int result = jennysSubtrees(n, r, edges);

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
