class Solution {
public:
    vector<int> maximumWeight(int n, vector<vector<int>> edges, vector<int>& queries) {
        vector<int> parent(n + 1), sz(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);

        function<int(int)> find = [&](int x) {
            if (parent[x] == x)
                return x;
            return parent[x] = find(parent[x]);
        };

        sort(edges.begin(), edges.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[2] < b[2];
             });

        int q = queries.size();
        vector<pair<int, int>> sortedQueries;

        for (int i = 0; i < q; i++) {
            sortedQueries.push_back({queries[i], i});
        }

        sort(sortedQueries.begin(), sortedQueries.end());

        vector<int> ans(q);
        long long total = 0;
        int j = 0;

        for (auto [limit, idx] : sortedQueries) {
            while (j < (int)edges.size() && edges[j][2] <= limit) {
                int u = find(edges[j][0]);
                int v = find(edges[j][1]);

                if (u != v) {
                    if (sz[u] < sz[v])
                        swap(u, v);

                    total += 1LL * sz[u] * sz[v];

                    parent[v] = u;
                    sz[u] += sz[v];
                }

                j++;
            }

            ans[idx] = static_cast<int>(total);
        }

        return ans;
    }
};