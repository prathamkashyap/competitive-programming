// class Solution {
// public:
//     int minMoves(vector<string>& classroom, int energy) {
//         int m = classroom.size();
//         int n = classroom[0].size();

//         vector<pair<int, int>> litter;
//         int sr = 0, sc = 0;

//         for (int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if (classroom[i][j] == 'S') {
//                     sr = i;
//                     sc = j;
//                 }
//                 else if (classroom[i][j] == 'L') {
//                     litter.push_back({i, j});
//                 }
//             }
//         }

//         int total = litter.size();

//         if (total == 0)
//             return 0;

//         vector<vector<int>> litterId(m, vector<int>(n, -1));

//         for (int i = 0; i < total; i++) {
//             litterId[litter[i].first][litter[i].second] = i;
//         }

//         unordered_map<long long, int> dist;

//         auto encode = [&](int r, int c, int e, int mask) {
//             long long key = r;

//             key = key * n + c;
//             key = key * (energy + 1) + e;
//             key = key * (1LL << total) + mask;

//             return key;
//         };

//         queue<array<int, 4>> q;

//         int startMask = 0;
//         long long startKey = encode(sr, sc, energy, startMask);

//         dist[startKey] = 0;
//         q.push({sr, sc, energy, startMask});

//         int dr[] = {1, -1, 0, 0};
//         int dc[] = {0, 0, 1, -1};

//         while (!q.empty()) {
//             auto [r, c, e, mask] = q.front();
//             q.pop();

//             int moves = dist[encode(r, c, e, mask)];

//             if (mask == (1 << total) - 1)
//                 return moves;

//             if (e == 0)
//                 continue;

//             for (int d = 0; d < 4; d++) {
//                 int nr = r + dr[d];
//                 int nc = c + dc[d];

//                 if (nr < 0 || nr >= m ||
//                     nc < 0 || nc >= n)
//                     continue;

//                 if (classroom[nr][nc] == 'X')
//                     continue;

//                 int ne = e - 1;
//                 int nmask = mask;

//                 if (litterId[nr][nc] != -1)
//                     nmask |= 1 << litterId[nr][nc];

//                 if (classroom[nr][nc] == 'R')
//                     ne = energy;

//                 long long key = encode(nr, nc, ne, nmask);

//                 if (!dist.count(key)) {
//                     dist[key] = moves + 1;
//                     q.push({nr, nc, ne, nmask});
//                 }
//             }
//         }

//         return -1;
//     }
// };


// /*
// -------------------------------------------------------
// Problem 3568. Minimum Moves to Clean the Classroom

// Approach : BFS + Bitmasking
// Pattern  : Grid BFS / State Compression

// Time      : O(m * n * energy * 2^L)
// Aux Space : O(m * n * energy * 2^L)

// Key Insight:
// Represent each BFS state as:

//     (row, col, energy, mask)

// where `mask` records which litter cells have already
// been cleaned.

// BFS guarantees the first time we reach a state with all
// litter cleaned, the number of moves is minimum.

// When moving:
// - Energy decreases by 1.
// - Moving onto a litter cell cleans it.
// - Moving onto a cell containing a recharge source restores
//   energy to the initial value.

// -------------------------------------------------------
// */


/*
-------------------------------------------------------
Problem 3568. Minimum Moves to Clean the Classroom

Approach : BFS + Bitmasking + State Dominance
Pattern  : Grid BFS / State Compression

Time      : O(m * n * 2^L * 4)
Aux Space : O(m * n * 2^L)

Key Insight:
For the same (row, col, mask), a state with more remaining
energy always dominates a state with less remaining energy.

Therefore, store only the maximum energy reached for each
(row, col, mask). Any state whose energy is not greater than
the stored value can be skipped.

-------------------------------------------------------
*/

class Solution {
public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size();
        int n = classroom[0].size();

        vector<vector<int>> id(m, vector<int>(n, -1));

        int sr = 0, sc = 0;
        int litterCount = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (classroom[i][j] == 'S') {
                    sr = i;
                    sc = j;
                }
                else if (classroom[i][j] == 'L') {
                    id[i][j] = litterCount++;
                }
            }
        }

        if (litterCount == 0)
            return 0;

        int fullMask = (1 << litterCount) - 1;

        vector<vector<vector<int>>> best(
            m,
            vector<vector<int>>(n, vector<int>(1 << litterCount, -1))
        );

        queue<array<int, 4>> q;

        int startMask = fullMask;

        q.push({sr, sc, energy, startMask});
        best[sr][sc][startMask] = energy;

        int dr[] = {1, -1, 0, 0};
        int dc[] = {0, 0, 1, -1};

        int moves = 0;

        while (!q.empty()) {
            int size = q.size();

            while (size--) {
                auto [r, c, e, mask] = q.front();
                q.pop();

                if (mask == 0)
                    return moves;

                if (e == 0)
                    continue;

                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr < 0 || nr >= m ||
                        nc < 0 || nc >= n ||
                        classroom[nr][nc] == 'X')
                        continue;

                    int ne = e - 1;
                    int nmask = mask;

                    if (classroom[nr][nc] == 'R')
                        ne = energy;

                    if (classroom[nr][nc] == 'L')
                        nmask &= ~(1 << id[nr][nc]);

                    if (ne <= best[nr][nc][nmask])
                        continue;

                    best[nr][nc][nmask] = ne;
                    q.push({nr, nc, ne, nmask});
                }
            }

            moves++;
        }

        return -1;
    }
};