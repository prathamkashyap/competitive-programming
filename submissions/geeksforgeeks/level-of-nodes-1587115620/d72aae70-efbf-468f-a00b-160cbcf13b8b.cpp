#include <queue>
#include <vector>

using namespace std;

class Solution {
  public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int v = static_cast<int>(adj.size());
        if (x < 0 || x >= v) {
            return -1;
        }
        if (x == 0) {
            return 0;
        }

        vector<int> dist(v, -1);
        queue<int> q;

        dist[0] = 0;
        q.push(0);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int next : adj[curr]) {
                if (dist[next] == -1) {
                    dist[next] = dist[curr] + 1;
                    if (next == x) {
                        return dist[next];
                    }
                    q.push(next);
                }
            }
        }

        return -1;
    }
};
