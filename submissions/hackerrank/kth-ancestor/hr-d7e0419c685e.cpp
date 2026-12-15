#include <iostream>
#include <vector>

using namespace std;

const int MAX_NODE = 100000;
const int LOG = 20;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int P;
        cin >> P;

        vector<int> parent(MAX_NODE + 1, 0);
        vector<bool> active(MAX_NODE + 1, false);

        // Read the initial tree.
        // X Y means Y is the parent of X.
        for (int i = 0; i < P; ++i) {
            int X, Y;
            cin >> X >> Y;

            parent[X] = Y;
            active[X] = true;
        }

        // up[j][x] = the 2^j-th ancestor of x.
        vector<vector<int>> up(
            LOG, vector<int>(MAX_NODE + 1, 0)
        );

        // Build the binary lifting table.
        for (int x = 1; x <= MAX_NODE; ++x) {
            up[0][x] = parent[x];
        }

        for (int j = 1; j < LOG; ++j) {
            for (int x = 1; x <= MAX_NODE; ++x) {
                up[j][x] = up[j - 1][up[j - 1][x]];
            }
        }

        int Q;
        cin >> Q;

        while (Q--) {
            int type;
            cin >> type;

            if (type == 0) {
                // Add X as a child of Y.
                int Y, X;
                cin >> Y >> X;

                active[X] = true;
                parent[X] = Y;

                up[0][X] = Y;

                // Compute all ancestors of the new node.
                for (int j = 1; j < LOG; ++j) {
                    up[j][X] =
                        up[j - 1][up[j - 1][X]];
                }
            } 
            else if (type == 1) {
                // Remove leaf node X.
                int X;
                cin >> X;

                active[X] = false;
            } 
            else if (type == 2) {
                // Find the K-th ancestor of X.
                int X;
                long long K;
                cin >> X >> K;

                if (X < 1 || X > MAX_NODE ||
                    !active[X] || K > MAX_NODE) {
                    cout << 0 << '\n';
                    continue;
                }

                int current = X;

                for (int j = 0; j < LOG; ++j) {
                    if (K & (1LL << j)) {
                        current = up[j][current];

                        if (current == 0) {
                            break;
                        }
                    }
                }

                if (current == 0 || !active[current]) {
                    cout << 0 << '\n';
                } else {
                    cout << current << '\n';
                }
            }
        }
    }

    return 0;
}
