class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();

        vector<vector<int>> adj(n);
        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        vector<int> newParent = parent;
        vector<int> last(26, -1);
        vector<int> order;
        order.reserve(n);

        vector<array<int, 3>> st;
        st.push_back({0, 0, -1});

        while (!st.empty()) {
            auto [u, state, prev] = st.back();
            st.pop_back();

            int c = s[u] - 'a';

            if (state == 0) {
                int old = last[c];

                if (old != -1) {
                    newParent[u] = old;
                }

                last[c] = u;
                order.push_back(u);

                st.push_back({u, 1, old});

                for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                    st.push_back({adj[u][i], 0, -1});
                }
            } else {
                last[c] = prev;
            }
        }

        vector<int> ans(n, 1);

        for (int i = n - 1; i > 0; i--) {
            int u = order[i];
            ans[newParent[u]] += ans[u];
        }

        return ans;
    }
};