#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <utility>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<string> a(n);
    for (string &s : a)
        cin >> s;

    int si, sj;
    cin >> si >> sj;
    --si;
    --sj;

    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pair<int, int>> qu;

    if (a[si][sj] == 'O') {
        dist[si][sj] = 0;
        qu.push({si, sj});
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!qu.empty()) {
        auto [x, y] = qu.front();
        qu.pop();

        for (int k = 0; k < 4; ++k) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m)
                continue;

            if (a[nx][ny] == '*' || dist[nx][ny] != -1)
                continue;

            dist[nx][ny] = dist[x][y] + 1;
            qu.push({nx, ny});
        }
    }

    while (q--) {
        int x, y;
        cin >> x >> y;
        --x;
        --y;

        cout << dist[x][y] << '\n';
    }

    return 0;
}