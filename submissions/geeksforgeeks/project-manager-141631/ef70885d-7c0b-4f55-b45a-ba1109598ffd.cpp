class Solution {
public:
    int minTime(vector<int>& duration, vector<vector<int>>& dependencies) {
        int n = duration.size();

        vector<vector<int>> adj(n);
        vector<int> indegree(n, 0);

        for (auto &e : dependencies) {
            int u = e[0];
            int v = e[1];

            adj[u].push_back(v);
            indegree[v]++;
        }

        queue<int> q;
        vector<long long> finish(n, 0);

        // Modules with no dependencies can start immediately.
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
                finish[i] = duration[i];
            }
        }

        int processed = 0;
        long long answer = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            processed++;
            answer = max(answer, finish[u]);

            for (int v : adj[u]) {
                finish[v] = max(finish[v],
                                finish[u] + duration[v]);

                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        // Cycle exists.
        if (processed != n)
            return -1;

        return (int)answer;
    }
};