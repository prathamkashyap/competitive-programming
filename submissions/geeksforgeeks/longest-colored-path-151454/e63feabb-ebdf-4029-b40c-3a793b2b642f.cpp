class Solution {
public:
    int longestPath(string &s, vector<vector<int>> &edges) {
        int n = s.size();

        vector<vector<int>> adj(n);

        for (auto &e : edges) {
            int u = e[0] - 1;
            int v = e[1] - 1;

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> parent(n, -1);
        vector<int> order;
        order.reserve(n);

        parent[0] = 0;
        order.push_back(0);

        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];

            for (int v : adj[u]) {
                if (parent[v] != -1)
                    continue;

                parent[v] = u;
                order.push_back(v);
            }
        }

        vector<int> same(n, 1);
        vector<int> valid(n, 1);

        int answer = 1;

        for (int idx = n - 1; idx >= 0; idx--) {
            int u = order[idx];

            int same1 = 0, same2 = 0;
            int sameId1 = -1, sameId2 = -1;

            int valid1 = 0, valid2 = 0;
            int validId1 = -1, validId2 = -1;

            int diffBest = 0;

            for (int v : adj[u]) {
                if (parent[v] != u)
                    continue;

                if (s[v] == s[u]) {
                    if (same[v] > same1) {
                        same2 = same1;
                        sameId2 = sameId1;
                        same1 = same[v];
                        sameId1 = v;
                    } else if (same[v] > same2) {
                        same2 = same[v];
                        sameId2 = v;
                    }

                    if (valid[v] > valid1) {
                        valid2 = valid1;
                        validId2 = validId1;
                        valid1 = valid[v];
                        validId1 = v;
                    } else if (valid[v] > valid2) {
                        valid2 = valid[v];
                        validId2 = v;
                    }
                } else {
                    diffBest = max(diffBest, same[v]);
                }
            }

            same[u] = 1 + same1;
            valid[u] = 1 + max(valid1, diffBest);

            // Path consisting entirely of the same color.
            answer = max(answer, 1 + same1 + same2);

            // Same-color branch + different-color branch.
            answer = max(answer, 1 + same1 + diffBest);

            // One same-color branch may contain the color transition,
            // while another same-color branch stays in the original color.
            if (validId1 != -1 && sameId1 != -1) {
                if (validId1 != sameId1) {
                    answer = max(answer, 1 + valid1 + same1);
                } else {
                    answer = max(answer, 1 + valid1 + same2);
                    answer = max(answer, 1 + valid2 + same1);
                }
            }

            answer = max(answer, valid[u]);
        }

        return answer;
    }
};