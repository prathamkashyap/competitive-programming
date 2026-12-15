#include <bits/stdc++.h>
using namespace std;

int tspGrid(vector<vector<int>> horizontal, vector<vector<int>> vertical) {
    int m = horizontal.size();
    int n = m ? horizontal[0].size() + 1 : 0;

    if (m == 0 || n == 1 || (m * n) % 2 != 0)
        return 0;

    const int INF = 1e9;

    if (n > m) {
        vector<vector<int>> h(n, vector<int>(m - 1));
        vector<vector<int>> v(n - 1, vector<int>(m));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n - 1; j++) {
                v[j][i] = horizontal[i][j];
            }
        }

        for (int i = 0; i < m - 1; i++) {
            for (int j = 0; j < n; j++) {
                h[j][i] = vertical[i][j];
            }
        }

        horizontal.swap(h);
        vertical.swap(v);
        swap(m, n);
    }

    if (m == 1 || n == 1)
        return 0;

    unordered_map<int, int> dp, ndp;
    dp.reserve(100000);
    ndp.reserve(100000);

    dp[0] = 0;

    auto get = [](int state, int pos) {
        return (state >> (2 * pos)) & 3;
    };

    auto setPlug = [](int state, int pos, int val) {
        state &= ~(3 << (2 * pos));
        state |= val << (2 * pos);
        return state;
    };

    auto update = [&](unordered_map<int, int>& mp, int state, int cost) {
        auto it = mp.find(state);

        if (it == mp.end()) {
            mp.emplace(state, cost);
        } else if (cost < it->second) {
            it->second = cost;
        }
    };

    for (int i = 0; i < m; i++) {
        if (i > 0) {
            ndp.clear();

            for (auto [state, cost] : dp) {
                if (get(state, n) == 0) {
                    update(ndp, state << 2, cost);
                }
            }

            dp.swap(ndp);
        }

        for (int j = 0; j < n; j++) {
            ndp.clear();

            bool canRight = (j + 1 < n);
            bool canDown = (i + 1 < m);

            for (auto [state, cost] : dp) {
                int a = get(state, j);
                int b = get(state, j + 1);

                int base = setPlug(state, j, 0);
                base = setPlug(base, j + 1, 0);

                if (a == 0 && b == 0) {
                    if (canRight && canDown) {
                        int ns = setPlug(base, j, 1);
                        ns = setPlug(ns, j + 1, 2);

                        int nc = cost + horizontal[i][j]
                                      + vertical[i][j];

                        update(ndp, ns, nc);
                    }
                } else if (a == 0 || b == 0) {
                    int plug = a ? a : b;

                    if (canDown) {
                        int ns = setPlug(base, j, plug);
                        update(ndp, ns, cost + vertical[i][j]);
                    }

                    if (canRight) {
                        int ns = setPlug(base, j + 1, plug);
                        update(ndp, ns, cost + horizontal[i][j]);
                    }
                } else {
                    if (a == 1 && b == 2) {
                        if (i == m - 1 && j == n - 1 && base == 0) {
                            update(ndp, 0, cost);
                        }
                    } else if (a == 2 && b == 1) {
                        update(ndp, base, cost);
                    } else if (a == 1 && b == 1) {
                        int balance = 0;

                        for (int k = j + 2; k <= n; k++) {
                            int plug = get(state, k);

                            if (plug == 1) {
                                balance++;
                            } else if (plug == 2) {
                                if (balance == 0) {
                                    int ns = setPlug(base, k, 1);
                                    update(ndp, ns, cost);
                                    break;
                                }

                                balance--;
                            }
                        }
                    } else if (a == 2 && b == 2) {
                        int balance = 0;

                        for (int k = j - 1; k >= 0; k--) {
                            int plug = get(state, k);

                            if (plug == 2) {
                                balance++;
                            } else if (plug == 1) {
                                if (balance == 0) {
                                    int ns = setPlug(base, k, 2);
                                    update(ndp, ns, cost);
                                    break;
                                }

                                balance--;
                            }
                        }
                    }
                }
            }

            dp.swap(ndp);

            if (dp.empty())
                return 0;
        }
    }

    auto it = dp.find(0);

    return it == dp.end() ? 0 : it->second;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<vector<int>> horizontal(m, vector<int>(max(0, n - 1)));
    vector<vector<int>> vertical(max(0, m - 1), vector<int>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n - 1; j++) {
            cin >> horizontal[i][j];
        }
    }

    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < n; j++) {
            cin >> vertical[i][j];
        }
    }

    cout << tspGrid(horizontal, vertical) << '\n';

    return 0;
}
