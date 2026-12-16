#include <bits/stdc++.h>
using namespace std;

const int dx[] = {-1, 1, 0, 0};
const int dy[] = {0, 0, -1, 1};

void dfs(int x, int y, int id,
         vector<string> &g,
         vector<vector<int>> &comp) {
    int n = g.size(), m = g[0].size();

    stack<pair<int, int>> st;
    st.push({x, y});
    comp[x][y] = id;

    while (!st.empty()) {
        auto [r, c] = st.top();
        st.pop();

        for (int k = 0; k < 4; k++) {
            int nr = r + dx[k];
            int nc = c + dy[k];

            if (nr < 0 || nr >= n || nc < 0 || nc >= m)
                continue;

            if (g[nr][nc] == '#' && comp[nr][nc] == -1) {
                comp[nr][nc] = id;
                st.push({nr, nc});
            }
        }
    }
}

int solve(int n, int m, vector<string> &g) {
    vector<vector<int>> comp(n, vector<int>(m, -1));

    int id = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '#' && comp[i][j] == -1)
                dfs(i, j, id++, g, comp);
        }
    }

    vector<int> best(id, 0);

    // Scan rows
    for (int i = 0; i < n; i++) {
        int j = 0;

        while (j < m) {
            if (g[i][j] == '.') {
                j++;
                continue;
            }

            int s = j;
            int cid = comp[i][j];

            while (j < m && g[i][j] == '#')
                j++;

            best[cid] = max(best[cid], j - s);
        }
    }

    // Scan columns
    for (int j = 0; j < m; j++) {
        int i = 0;

        while (i < n) {
            if (g[i][j] == '.') {
                i++;
                continue;
            }

            int s = i;
            int cid = comp[i][j];

            while (i < n && g[i][j] == '#')
                i++;

            best[cid] = max(best[cid], i - s);
        }
    }

    int ans = 0;
    for (int x : best)
        ans = max(ans, x);

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<string> g(n);
        for (int i = 0; i < n; i++)
            cin >> g[i];

        cout << solve(n, m, g) << '\n';
    }

    return 0;
}