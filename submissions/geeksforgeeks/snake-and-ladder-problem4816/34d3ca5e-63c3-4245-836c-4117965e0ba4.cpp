class Solution {
  public:
      int minThrows(int n, vector<int>& lad, vector<int>& sn) {
          int total = n * n;
          vector<int> jump(total + 1, -1);

          for (int i = 0; i < (int)lad.size(); i += 2)
              jump[lad[i]] = lad[i + 1];

          for (int i = 0; i < (int)sn.size(); i += 2)
              jump[sn[i]] = sn[i + 1];

          vector<int> dist(total + 1, -1);
          queue<int> q;

          dist[1] = 0;
          q.push(1);

          while (!q.empty()) {
              int u = q.front();
              q.pop();

              if (u == total)
                  return dist[u];

              for (int dice = 1; dice <= 6 && u + dice <= total; dice++) {
                  int v = u + dice;

                  if (jump[v] != -1)
                      v = jump[v];

                  if (dist[v] == -1) {
                      dist[v] = dist[u] + 1;
                      q.push(v);
                  }
              }
          }

          return -1;
      }
  };