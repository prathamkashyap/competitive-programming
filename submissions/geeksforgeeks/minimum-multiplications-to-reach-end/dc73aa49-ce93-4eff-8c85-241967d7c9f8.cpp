class Solution {
public:
    int minSteps(vector<int>& arr, int start, int end) {
        if (start == end) {
            return 0;
        }

        const int MOD = 1000;

        vector<int> dist(MOD, -1);
        queue<int> q;

        dist[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            for (int num : arr) {
                int next = (current * num) % MOD;

                if (dist[next] == -1) {
                    dist[next] = dist[current] + 1;

                    if (next == end) {
                        return dist[next];
                    }

                    q.push(next);
                }
            }
        }

        return -1;
    }
};