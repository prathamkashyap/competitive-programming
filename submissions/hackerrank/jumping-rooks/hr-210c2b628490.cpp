#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

#include <vector>
#include <string>
#include <queue>
#include <utility>
#include <functional>
#include <algorithm>
#include <limits>

using namespace std;

using ll = long long;

class MinCostMaxFlow {
private:
    struct Edge {
        int to;
        int rev;
        int cap;
        ll cost;
    };

    vector<vector<Edge>> graph;

public:
    explicit MinCostMaxFlow(int n) : graph(n) {}

    void addEdge(int u, int v, int cap, ll cost) {
        Edge forward{v, static_cast<int>(graph[v].size()), cap, cost};
        Edge reverse{u, static_cast<int>(graph[u].size()), 0, -cost};

        graph[u].push_back(forward);
        graph[v].push_back(reverse);
    }

    ll minCostFlow(int source, int sink, int requiredFlow) {
        int n = static_cast<int>(graph.size());
        const ll INF = numeric_limits<ll>::max() / 4;

        vector<ll> potential(n, 0);
        vector<ll> dist(n);
        vector<int> parentVertex(n), parentEdge(n);

        int flow = 0;
        ll totalCost = 0;

        while (flow < requiredFlow) {
            fill(dist.begin(), dist.end(), INF);
            fill(parentVertex.begin(), parentVertex.end(), -1);

            priority_queue<
                pair<ll, int>,
                vector<pair<ll, int>>,
                greater<pair<ll, int>>
            > pq;

            dist[source] = 0;
            pq.push({0, source});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d != dist[u]) {
                    continue;
                }

                for (int i = 0; i < static_cast<int>(graph[u].size()); ++i) {
                    const Edge& e = graph[u][i];

                    if (e.cap == 0) {
                        continue;
                    }

                    ll nd = d + e.cost + potential[u] - potential[e.to];

                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        parentVertex[e.to] = u;
                        parentEdge[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }

            if (dist[sink] == INF) {
                break;
            }

            for (int i = 0; i < n; ++i) {
                if (dist[i] != INF) {
                    potential[i] += dist[i];
                }
            }

            int add = requiredFlow - flow;
            ll pathCost = 0;

            for (int v = sink; v != source; v = parentVertex[v]) {
                const Edge& e = graph[parentVertex[v]][parentEdge[v]];
                add = min(add, e.cap);
                pathCost += e.cost;
            }

            for (int v = sink; v != source; v = parentVertex[v]) {
                int u = parentVertex[v];
                int ei = parentEdge[v];
                int rev = graph[u][ei].rev;

                graph[u][ei].cap -= add;
                graph[v][rev].cap += add;
            }

            flow += add;
            totalCost += pathCost * add;
        }

        return totalCost;
    }
};

int jumpingRooks(int k, vector<string> board) {
    int n = static_cast<int>(board.size());

    vector<vector<int>> horizontal(n, vector<int>(n, -1));
    vector<vector<int>> vertical(n, vector<int>(n, -1));

    vector<int> horizontalDegree;
    vector<int> verticalDegree;

    int hCount = 0;
    int vCount = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] != '.' ||
                (j > 0 && board[i][j - 1] == '.')) {
                continue;
            }

            int id = hCount++;
            int length = 0;

            for (int c = j; c < n && board[i][c] == '.'; ++c) {
                horizontal[i][c] = id;
                ++length;
            }

            horizontalDegree.push_back(length);
        }
    }

    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < n; ++i) {
            if (board[i][j] != '.' ||
                (i > 0 && board[i - 1][j] == '.')) {
                continue;
            }

            int id = vCount++;
            int length = 0;

            for (int r = i; r < n && board[r][j] == '.'; ++r) {
                vertical[r][j] = id;
                ++length;
            }

            verticalDegree.push_back(length);
        }
    }

    int source = hCount + vCount;
    int sink = source + 1;

    MinCostMaxFlow mcmf(sink + 1);

    for (int h = 0; h < hCount; ++h) {
        for (int cost = 0; cost < horizontalDegree[h]; ++cost) {
            mcmf.addEdge(source, h, 1, cost);
        }
    }

    for (int v = 0; v < vCount; ++v) {
        for (int cost = 0; cost < verticalDegree[v]; ++cost) {
            mcmf.addEdge(hCount + v, sink, 1, cost);
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (board[i][j] == '.') {
                mcmf.addEdge(
                    horizontal[i][j],
                    hCount + vertical[i][j],
                    1,
                    0
                );
            }
        }
    }

    return static_cast<int>(mcmf.minCostFlow(source, sink, k));
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<string> board(n);

    for (int i = 0; i < n; i++) {
        string board_item;
        getline(cin, board_item);

        board[i] = board_item;
    }

    int result = jumpingRooks(k, board);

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
