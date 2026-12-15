#include <bits/stdc++.h>
using namespace std;

long gridlandMetro(int n, int m, int k, vector<vector<int>> track) {
    sort(track.begin(), track.end());   // by row, then start column, then end column

    long long covered = 0;
    int curRow = -1;
    long long curL = 0, curR = -1;

    for (auto &t : track) {
        int r = t[0], c1 = t[1], c2 = t[2];
        if (r != curRow) {
            if (curRow != -1) covered += curR - curL + 1;   // close previous row's interval
            curRow = r;
            curL = c1;
            curR = c2;
        } else if (c1 <= curR + 1 || c1 <= curR) {
            curR = max<long long>(curR, c2);                // overlap: extend
        } else {
            covered += curR - curL + 1;                     // gap: close and start new
            curL = c1;
            curR = c2;
        }
    }
    if (curRow != -1) covered += curR - curL + 1;

    return (long long)n * m - covered;
}

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> track(k, vector<int>(3));
    for (int i = 0; i < k; i++)
        cin >> track[i][0] >> track[i][1] >> track[i][2];
    cout << gridlandMetro(n, m, k, track) << "\n";
    return 0;
}
