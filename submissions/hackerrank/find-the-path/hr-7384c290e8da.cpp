#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'shortestPath' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY a
 *  2. 2D_INTEGER_ARRAY queries
 */

#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <utility>
#include <limits>

using namespace std;

class GridPathSolver {
private:
    using ll = long long;

    static constexpr ll INF = (1LL << 62);

    int n, m;
    const vector<vector<int>>& a;

    struct MidData {
        int left = 0;
        vector<vector<ll>> dist;
    };

    vector<MidData> data;

    void dijkstra(int l, int r, int mid, int sourceRow,
                  vector<ll>& dist) {
        int width = r - l + 1;
        int total = width * n;

        dist.assign(total, INF);

        auto id = [&](int row, int col) {
            return (col - l) * n + row;
        };

        int source = id(sourceRow, mid);
        dist[source] = a[sourceRow][mid];

        priority_queue<
            pair<ll, int>,
            vector<pair<ll, int>>,
            greater<pair<ll, int>>
        > pq;

        pq.push({dist[source], source});

        while (!pq.empty()) {
            auto [cost, u] = pq.top();
            pq.pop();

            if (cost != dist[u]) {
                continue;
            }

            int row = u % n;
            int col = l + u / n;

            auto relax = [&](int v, int weight) {
                ll nextCost = cost + weight;

                if (nextCost < dist[v]) {
                    dist[v] = nextCost;
                    pq.push({nextCost, v});
                }
            };

            if (row > 0) {
                relax(u - 1, a[row - 1][col]);
            }

            if (row + 1 < n) {
                relax(u + 1, a[row + 1][col]);
            }

            if (col > l) {
                relax(u - n, a[row][col - 1]);
            }

            if (col < r) {
                relax(u + n, a[row][col + 1]);
            }
        }
    }

    void build(int l, int r) {
        if (l > r) {
            return;
        }

        int mid = (l + r) / 2;

        data[mid].left = l;
        data[mid].dist.resize(n);

        for (int row = 0; row < n; ++row) {
            dijkstra(l, r, mid, row, data[mid].dist[row]);
        }

        build(l, mid - 1);
        build(mid + 1, r);
    }

    void answerQuery(int l, int r,
                     int r1, int c1, int r2, int c2,
                     ll& best) const {
        if (l > r) {
            return;
        }

        int mid = (l + r) / 2;
        const MidData& current = data[mid];

        for (int row = 0; row < n; ++row) {
            const vector<ll>& dist = current.dist[row];

            int index1 = (c1 - current.left) * n + r1;
            int index2 = (c2 - current.left) * n + r2;

            ll d1 = dist[index1];
            ll d2 = dist[index2];

            if (d1 != INF && d2 != INF) {
                best = min(best, d1 + d2 - a[row][mid]);
            }
        }

        if (c1 < mid && c2 < mid) {
            answerQuery(l, mid - 1, r1, c1, r2, c2, best);
        } else if (c1 > mid && c2 > mid) {
            answerQuery(mid + 1, r, r1, c1, r2, c2, best);
        }
    }

public:
    explicit GridPathSolver(const vector<vector<int>>& grid)
        : n(static_cast<int>(grid.size())),
          m(static_cast<int>(grid[0].size())),
          a(grid),
          data(m) {
        build(0, m - 1);
    }

    vector<int> solve(const vector<vector<int>>& queries) const {
        vector<int> result;
        result.reserve(queries.size());

        for (const vector<int>& q : queries) {
            int r1 = q[0];
            int c1 = q[1];
            int r2 = q[2];
            int c2 = q[3];

            ll best = INF;

            answerQuery(0, m - 1, r1, c1, r2, c2, best);

            result.push_back(static_cast<int>(best));
        }

        return result;
    }
};

vector<int> shortestPath(vector<vector<int>> a,
                         vector<vector<int>> queries) {
    if (a.empty() || a[0].empty()) {
        return {};
    }

    GridPathSolver solver(a);
    return solver.solve(queries);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> a(n);

    for (int i = 0; i < n; i++) {
        a[i].resize(m);

        string a_row_temp_temp;
        getline(cin, a_row_temp_temp);

        vector<string> a_row_temp = split(rtrim(a_row_temp_temp));

        for (int j = 0; j < m; j++) {
            int a_row_item = stoi(a_row_temp[j]);

            a[i][j] = a_row_item;
        }
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(4);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 4; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = shortestPath(a, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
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
