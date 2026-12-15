#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<string> grid(n);

    for (int i = 0; i < n; ++i) {
        cin >> grid[i];
    }

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    int totalCells = n * m;

    // tunnel[u] = the other endpoint of tunnel u.
    vector<int> tunnel(totalCells, -1);

    for (int i = 0; i < k; ++i) {
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;

        --r1;
        --c1;
        --r2;
        --c2;

        int u = r1 * m + c1;
        int v = r2 * m + c2;

        tunnel[u] = v;
        tunnel[v] = u;
    }

    // Assign IDs to all non-wall, non-mine cells.
    vector<int> id(totalCells, -1);
    vector<int> cell;

    int start = -1;

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            if (grid[r][c] == '#' || grid[r][c] == '*') {
                continue;
            }

            int p = r * m + c;

            id[p] = static_cast<int>(cell.size());
            cell.push_back(p);

            if (grid[r][c] == 'A') {
                start = id[p];
            }
        }
    }

    int V = static_cast<int>(cell.size());

    // Reverse graph for determining which states
    // can eventually reach an exit.
    vector<vector<int>> reverseGraph(V);

    for (int u = 0; u < V; ++u) {
        int p = cell[u];
        int r = p / m;
        int c = p % m;

        if (grid[r][c] == '%') {
            continue;
        }

        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
                continue;
            }

            if (grid[nr][nc] == '#' ||
                grid[nr][nc] == '*') {
                continue;
            }

            int destination = nr * m + nc;

            // Immediately teleport after entering a tunnel.
            if (tunnel[destination] != -1) {
                destination = tunnel[destination];
            }

            int v = id[destination];

            reverseGraph[v].push_back(u);
        }
    }

    // Mark all states from which an exit is reachable.
    vector<bool> canReachExit(V, false);
    queue<int> q;

    for (int u = 0; u < V; ++u) {
        int p = cell[u];

        if (grid[p / m][p % m] == '%') {
            canReachExit[u] = true;
            q.push(u);
        }
    }

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int u : reverseGraph[v]) {
            if (!canReachExit[u]) {
                canReachExit[u] = true;
                q.push(u);
            }
        }
    }

    if (start == -1 || !canReachExit[start]) {
        cout << fixed << setprecision(12) << 0.0L << '\n';
        return 0;
    }

    // Only non-exit states capable of reaching an exit
    // need variables in the linear system.
    vector<int> var(V, -1);
    int S = 0;

    for (int u = 0; u < V; ++u) {
        int p = cell[u];

        if (grid[p / m][p % m] != '%' && canReachExit[u]) {
            var[u] = S++;
        }
    }

    // Augmented matrix: S equations and S variables.
    vector<vector<long double>> a(
        S, vector<long double>(S + 1, 0.0L)
    );

    // Construct probability equations.
    for (int u = 0; u < V; ++u) {
        int row = var[u];

        if (row == -1) {
            continue;
        }

        int p = cell[u];
        int r = p / m;
        int c = p % m;

        int degree = 0;

        // Count every adjacent cell except obstacles.
        // Mines must be included in the denominator.
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
                continue;
            }

            if (grid[nr][nc] != '#') {
                ++degree;
            }
        }

        a[row][row] = 1.0L;

        if (degree == 0) {
            continue;
        }

        long double probability = 1.0L / degree;

        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
                continue;
            }

            if (grid[nr][nc] == '#') {
                continue;
            }

            // Stepping on a mine contributes zero probability.
            if (grid[nr][nc] == '*') {
                continue;
            }

            int destination = nr * m + nc;

            if (tunnel[destination] != -1) {
                destination = tunnel[destination];
            }

            int v = id[destination];

            int vr = destination / m;
            int vc = destination % m;

            if (grid[vr][vc] == '%') {
                // Reaching an exit contributes probability 1.
                a[row][S] += probability;
            } else if (var[v] != -1) {
                // Move the unknown probability to the LHS.
                a[row][var[v]] -= probability;
            }

            // States unable to reach an exit have probability 0.
        }
    }

    // Gauss-Jordan elimination with partial pivoting.
    for (int col = 0; col < S; ++col) {
        int pivot = col;

        for (int r = col + 1; r < S; ++r) {
            if (fabsl(a[r][col]) > fabsl(a[pivot][col])) {
                pivot = r;
            }
        }

        if (a[pivot][col] == 0.0L) {
            continue;
        }

        if (pivot != col) {
            swap(a[pivot], a[col]);
        }

        long double divisor = a[col][col];

        for (int j = col; j <= S; ++j) {
            a[col][j] /= divisor;
        }

        for (int r = 0; r < S; ++r) {
            if (r == col) {
                continue;
            }

            long double factor = a[r][col];

            if (factor == 0.0L) {
                continue;
            }

            for (int j = col; j <= S; ++j) {
                a[r][j] -= factor * a[col][j];
            }
        }
    }

    long double answer = a[var[start]][S];

    // Remove negligible floating-point errors.
    if (answer < 0.0L && answer > -1e-12L) {
        answer = 0.0L;
    }

    if (answer > 1.0L && answer < 1.0L + 1e-12L) {
        answer = 1.0L;
    }

    cout << fixed << setprecision(12) << answer << '\n';

    return 0;
}
