#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int C, M;
    cin >> C >> M;

    vector<vector<int>> rank(C + 1, vector<int>(M + 1));

    // Country preferences
    for (int c = 1; c <= C; c++) {
        for (int i = 1; i <= M; i++) {
            int m;
            cin >> m;
            rank[c][m] = i;
        }
    }

    vector<vector<int>> pref(M + 1);
    vector<pair<int, int>> order;

    // Musician rating and preferences
    for (int m = 1; m <= M; m++) {
        int r;
        cin >> r;

        order.push_back({-r, m});

        pref[m].resize(C);
        for (int j = 0; j < C; j++)
            cin >> pref[m][j];
    }

    sort(order.begin(), order.end());

    vector<int> ptr(M + 1, 0);
    vector<int> matchCountry(C + 1, 0);
    vector<int> matchMusician(M + 1, 0);

    deque<int> freeMusicians;
    for (auto &x : order)
        freeMusicians.push_back(x.second);

    while (!freeMusicians.empty()) {
        int m = freeMusicians.front();
        freeMusicians.pop_front();

        while (ptr[m] < C) {
            int c = pref[m][ptr[m]++];

            if (matchCountry[c] == 0) {
                matchCountry[c] = m;
                matchMusician[m] = c;
                break;
            }

            int cur = matchCountry[c];

            if (rank[c][m] < rank[c][cur]) {
                matchCountry[c] = m;
                matchMusician[m] = c;

                matchMusician[cur] = 0;
                freeMusicians.push_back(cur);
                break;
            }
        }
    }

    for (int i = 1; i <= M; i++) {
        cout << matchMusician[i];
        if (i != M)
            cout << ' ';
    }

    return 0;
}