#include <algorithm>
#include <bitset>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

const int MAXN = 100100;
const int MAXQ = 100100;
const int TYPE1_BATCH = 1000;
const int TYPE2_BATCH = 600;
const int VERTEX_BLOCK = 20000;
const int INF = 1000000007;

vector<int> graph[MAXN];
vector<int> topo;
vector<int> type2Queries;
vector<pair<int, int>> pendingType1;

int queryType[MAXQ];
int queryNode[MAXQ];
int queryValue[MAXQ];
int queryAnswer[MAXQ];

int latestType1[MAXN];
int pendingBest[MAXN];
int minType2[MAXQ / TYPE2_BATCH + 3][MAXN];

bitset<VERTEX_BLOCK> reachable[MAXN];

int n, q;
int L, R;

void flushType1() {
    fill(pendingBest, pendingBest + n, -1);

    for (const auto& op : pendingType1) {
        pendingBest[op.first] =
            max(pendingBest[op.first], op.second);
    }

    pendingType1.clear();

    for (int u : topo) {
        latestType1[u] =
            max(latestType1[u], pendingBest[u]);

        for (int v : graph[u]) {
            pendingBest[v] =
                max(pendingBest[v], pendingBest[u]);
        }
    }
}

void addType1(int u, int queryIndex) {
    pendingType1.push_back({u, queryIndex});

    if (static_cast<int>(pendingType1.size()) >= TYPE1_BATCH) {
        flushType1();
    }
}

int getLatestType1(int u) {
    int result = latestType1[u];

    for (const auto& op : pendingType1) {
        if (reachable[op.first][u - L]) {
            result = max(result, op.second);
        }
    }

    return result;
}

void preprocessType2(int left, int right) {
    int blockIndex = left / TYPE2_BATCH;

    fill(
        minType2[blockIndex],
        minType2[blockIndex] + n,
        INF
    );

    for (int i = left; i < right; ++i) {
        int queryIndex = type2Queries[i];
        int u = queryNode[queryIndex];

        minType2[blockIndex][u] =
            min(minType2[blockIndex][u],
                queryValue[queryIndex]);
    }

    for (int u : topo) {
        for (int v : graph[u]) {
            minType2[blockIndex][v] =
                min(minType2[blockIndex][v],
                    minType2[blockIndex][u]);
        }
    }
}

int getMinType2(int u, int queryLeft, int queryRight) {
    int left = lower_bound(
        type2Queries.begin(),
        type2Queries.end(),
        queryLeft
    ) - type2Queries.begin();

    int right = lower_bound(
        type2Queries.begin(),
        type2Queries.end(),
        queryRight
    ) - type2Queries.begin();

    int result = INF;

    int firstFull =
        ((left + TYPE2_BATCH - 1) / TYPE2_BATCH)
        * TYPE2_BATCH;

    int lastFull = (right / TYPE2_BATCH) * TYPE2_BATCH;

    auto scan = [&](int from, int to) {
        for (int i = from; i < to; ++i) {
            int queryIndex = type2Queries[i];
            int source = queryNode[queryIndex];

            if (reachable[source][u - L]) {
                result = min(result, queryValue[queryIndex]);
            }
        }
    };

    if (firstFull > lastFull) {
        scan(left, right);
    } else {
        scan(left, firstFull);
        scan(lastFull, right);

        for (int blockIndex = firstFull / TYPE2_BATCH;
             blockIndex < lastFull / TYPE2_BATCH;
             ++blockIndex) {
            result = min(result, minType2[blockIndex][u]);
        }
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> n >> m >> q;

    vector<int> indegree(n, 0);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        graph[u].push_back(v);
        ++indegree[v];
    }

    queue<int> ready;

    for (int u = 0; u < n; ++u) {
        if (indegree[u] == 0) {
            ready.push(u);
        }
    }

    topo.reserve(n);

    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();

        topo.push_back(u);

        for (int v : graph[u]) {
            if (--indegree[v] == 0) {
                ready.push(v);
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        cin >> queryType[i] >> queryNode[i];

        --queryNode[i];
        queryValue[i] = -1;

        if (queryType[i] != 3) {
            cin >> queryValue[i];
        }

        if (queryType[i] == 2) {
            type2Queries.push_back(i);
        }
    }

    for (int i = 0;
         i + TYPE2_BATCH <= static_cast<int>(type2Queries.size());
         i += TYPE2_BATCH) {
        preprocessType2(i, i + TYPE2_BATCH);
    }

    for (L = 0; L < n; L += VERTEX_BLOCK) {
        R = min(n, L + VERTEX_BLOCK);

        for (int u = 0; u < n; ++u) {
            reachable[u].reset();
            latestType1[u] = -1;
        }

        pendingType1.clear();

        for (int i = n - 1; i >= 0; --i) {
            int u = topo[i];

            if (L <= u && u < R) {
                reachable[u].set(u - L);
            }

            for (int v : graph[u]) {
                reachable[u] |= reachable[v];
            }
        }

        for (int i = 0; i < q; ++i) {
            if (queryType[i] == 3) {
                int u = queryNode[i];

                if (u < L || u >= R) {
                    continue;
                }

                int lastUpdate = getLatestType1(u);

                int value = (lastUpdate >= 0)
                    ? queryValue[lastUpdate]
                    : 0;

                value = min(
                    value,
                    getMinType2(u, lastUpdate, i)
                );

                queryAnswer[i] = value;
            } else if (queryType[i] == 1) {
                addType1(queryNode[i], i);
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        if (queryType[i] == 3) {
            cout << queryAnswer[i] << '\n';
        }
    }

    return 0;
}
