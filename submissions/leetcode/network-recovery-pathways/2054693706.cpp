class Solution {
public:
    using ll = long long;
    using P = pair<ll, int>;

    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = online.size();

        vector<vector<pair<int, int>>> graph(n);

        int low = INT_MAX;
        int high = INT_MIN;

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];
            int w = e[2];

            if ((u != 0 && !online[u]) || (v != n-1 && !online[v]))
                continue;
            
            graph[u].push_back({v,w});
            low = min(low, w);
            high = max(high, w);
        }

        if (low == INT_MAX)
            return -1;

        auto check = [&](int limit) {
            vector<ll> dist(n, LLONG_MAX);
            priority_queue<P, vector<P>, greater<P>> pq;

            dist[0] = 0;
            pq.push({0, 0});

            while (!pq.empty()) {
                auto [cost, u] = pq.top();
                pq.pop();

                if (cost != dist[u])
                    continue;
                
                if (cost > k)
                    continue;

                if (u == n-1)
                    return true;
                
                for (auto &[v, w]: graph[u]) {
                    if (w < limit)
                        continue;

                    ll newCost = cost + w;

                    if (newCost < dist[v]) { 
                        dist[v] = newCost;
                        pq.push({newCost, v});
                    }
                }
            }
            return false;
        };

        int ans = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (check(mid)) {
                ans = mid;
                low = mid+1;
            }
            else {
                high = mid - 1;
            }
        }

        return ans;
    }
};