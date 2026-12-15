#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> g[3];

    for (int k = 0; k < 3; ++k) {
        g[k].assign(n, {});

        int m;
        cin >> m;

        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;

            --u;
            --v;

            g[k][u].push_back(v);
            g[k][v].push_back(u);
        }
    }

    for (int k = 1; k <= 2; ++k) {
        for (auto& adj : g[k]) {
            sort(adj.begin(), adj.end());
        }
    }

    int threshold = max(
        1,
        static_cast<int>(sqrt(static_cast<double>(max(1, n))))
    );

    int words = (n + 63) / 64;

    vector<vector<ull>> bits2(n), bits3(n);

    for (int v = 0; v < n; ++v) {
        if (static_cast<int>(g[1][v].size()) >= threshold) {
            bits2[v].assign(words, 0);

            for (int x : g[1][v]) {
                bits2[v][x >> 6] |= 1ULL << (x & 63);
            }
        }

        if (static_cast<int>(g[2][v].size()) >= threshold) {
            bits3[v].assign(words, 0);

            for (int x : g[2][v]) {
                bits3[v][x >> 6] |= 1ULL << (x & 63);
            }
        }
    }

    auto inBits = [](const vector<ull>& bits, int x) -> bool {
        return !bits.empty() &&
               ((bits[x >> 6] >> (x & 63)) & 1ULL);
    };

    long long answer = 0;

    for (int a = 0; a < n; ++a) {
        for (int b : g[0][a]) {
            if (a == b) {
                continue;
            }

            const auto& vb = g[1][b];
            const auto& wa = g[2][a];
            const auto& bb = bits2[b];
            const auto& ba = bits3[a];

            long long cnt = 0;

            if (!bb.empty() && !ba.empty()) {
                for (int w = 0; w < words; ++w) {
                    cnt += __builtin_popcountll(bb[w] & ba[w]);
                }

                if (inBits(bb, a) && inBits(ba, a)) {
                    --cnt;
                }

                if (inBits(bb, b) && inBits(ba, b)) {
                    --cnt;
                }
            } else if (!bb.empty()) {
                for (int c : wa) {
                    if (c != a && c != b && inBits(bb, c)) {
                        ++cnt;
                    }
                }
            } else if (!ba.empty()) {
                for (int c : vb) {
                    if (c != a && c != b && inBits(ba, c)) {
                        ++cnt;
                    }
                }
            } else {
                size_t i = 0;
                size_t j = 0;

                while (i < vb.size() && j < wa.size()) {
                    if (vb[i] == wa[j]) {
                        if (vb[i] != a && vb[i] != b) {
                            ++cnt;
                        }

                        ++i;
                        ++j;
                    } else if (vb[i] < wa[j]) {
                        ++i;
                    } else {
                        ++j;
                    }
                }
            }

            answer += cnt;
        }
    }

    cout << answer << '\n';

    return 0;
}
