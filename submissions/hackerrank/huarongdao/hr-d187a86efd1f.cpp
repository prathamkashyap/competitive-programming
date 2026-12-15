#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

const int MAXN = 200;
const int MAXCELLS = MAXN * MAXN;
const int INF = 1000000000;

const int DX[4] = {-1, 1, 0, 0};
const int DY[4] = {0, 0, -1, 1};
const int OPP[4] = {1, 0, 3, 2};

int n, m, K;

int board[MAXN][MAXN];
int reposition[MAXN][MAXN][4][4];

int seen[MAXCELLS];
int bfsDist[MAXCELLS];
int bfsQueue[MAXCELLS];

int stampId = 0;

inline bool valid(int r, int c) {
    return r >= 0 && r < n &&
           c >= 0 && c < m &&
           board[r][c] == 1;
}

void buildRepositionCosts(int cr, int cc, int startDir) {
    int startR = cr + DX[startDir];
    int startC = cc + DY[startDir];

    int centerId = cr * m + cc;
    int startId = startR * m + startC;

    int targetId[4];
    bool found[4] = {};
    int remaining = 0;

    for (int d = 0; d < 4; ++d) {
        int tr = cr + DX[d];
        int tc = cc + DY[d];

        reposition[cr][cc][startDir][d] = -1;
        targetId[d] = -1;

        if (!valid(tr, tc)) {
            found[d] = true;
            continue;
        }

        targetId[d] = tr * m + tc;

        if (d == startDir) {
            reposition[cr][cc][startDir][d] = 0;
            found[d] = true;
        } else {
            reposition[cr][cc][startDir][d] = K;
            ++remaining;
        }
    }

    if (remaining == 0) {
        return;
    }

    ++stampId;

    int head = 0;
    int tail = 0;

    bfsQueue[tail++] = startId;
    seen[startId] = stampId;
    bfsDist[startId] = 0;

    while (head < tail && remaining > 0) {
        int id = bfsQueue[head++];
        int depth = bfsDist[id];

        if (depth == K - 1) {
            continue;
        }

        int r = id / m;
        int c = id % m;

        for (int d = 0; d < 4; ++d) {
            int nr = r + DX[d];
            int nc = c + DY[d];

            if (!valid(nr, nc)) {
                continue;
            }

            int nid = nr * m + nc;

            if (nid == centerId || seen[nid] == stampId) {
                continue;
            }

            seen[nid] = stampId;
            bfsDist[nid] = depth + 1;

            for (int td = 0; td < 4; ++td) {
                if (!found[td] && targetId[td] == nid) {
                    reposition[cr][cc][startDir][td] = depth + 1;
                    found[td] = true;
                    --remaining;
                }
            }

            if (remaining == 0) {
                break;
            }

            bfsQueue[tail++] = nid;
        }
    }
}

void preprocess() {
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            if (!valid(r, c)) {
                continue;
            }

            for (int d = 0; d < 4; ++d) {
                if (valid(r + DX[d], c + DY[d])) {
                    buildRepositionCosts(r, c, d);
                }
            }
        }
    }
}

void getStartCosts(int er, int ec, int cr, int cc, int cost[4]) {
    int centerId = cr * m + cc;
    int startId = er * m + ec;

    int targetId[4];
    bool found[4] = {};
    int remaining = 0;

    for (int d = 0; d < 4; ++d) {
        int tr = cr + DX[d];
        int tc = cc + DY[d];

        targetId[d] = -1;
        cost[d] = -1;

        if (!valid(tr, tc)) {
            found[d] = true;
        } else {
            targetId[d] = tr * m + tc;

            if (targetId[d] == startId) {
                cost[d] = 0;
                found[d] = true;
            } else {
                cost[d] = K;
                ++remaining;
            }
        }
    }

    if (remaining == 0) {
        return;
    }

    ++stampId;

    int head = 0;
    int tail = 0;

    bfsQueue[tail++] = startId;
    seen[startId] = stampId;
    bfsDist[startId] = 0;

    while (head < tail && remaining > 0) {
        int id = bfsQueue[head++];
        int depth = bfsDist[id];

        if (depth == K - 1) {
            continue;
        }

        int r = id / m;
        int c = id % m;

        for (int d = 0; d < 4; ++d) {
            int nr = r + DX[d];
            int nc = c + DY[d];

            if (!valid(nr, nc)) {
                continue;
            }

            int nid = nr * m + nc;

            if (nid == centerId || seen[nid] == stampId) {
                continue;
            }

            seen[nid] = stampId;
            bfsDist[nid] = depth + 1;

            for (int td = 0; td < 4; ++td) {
                if (!found[td] && targetId[td] == nid) {
                    cost[td] = depth + 1;
                    found[td] = true;
                    --remaining;
                }
            }

            if (remaining == 0) {
                break;
            }

            bfsQueue[tail++] = nid;
        }
    }
}

vector<int> distancesToTarget(int tr, int tc) {
    vector<int> dist(n * m, -1);

    if (!valid(tr, tc)) {
        return dist;
    }

    queue<int> q;

    int start = tr * m + tc;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int id = q.front();
        q.pop();

        int r = id / m;
        int c = id % m;

        for (int d = 0; d < 4; ++d) {
            int nr = r + DX[d];
            int nc = c + DY[d];

            if (!valid(nr, nc)) {
                continue;
            }

            int nid = nr * m + nc;

            if (dist[nid] == -1) {
                dist[nid] = dist[id] + 1;
                q.push(nid);
            }
        }
    }

    return dist;
}

inline int heuristic(int cell, int dir,
                     const vector<int>& gridDist) {
    int d = gridDist[cell];

    if (d <= 0) {
        return 0;
    }

    int r = cell / m;
    int c = cell % m;

    int nr = r + DX[dir];
    int nc = c + DY[dir];

    int nextCell = nr * m + nc;

    return 3 * d -
           (gridDist[nextCell] == d - 1 ? 2 : 0);
}

int solveQuery(int er, int ec,
               int sr, int sc,
               int tr, int tc) {
    if (sr == tr && sc == tc) {
        return 0;
    }

    vector<int> gridDist = distancesToTarget(tr, tc);

    int startCell = sr * m + sc;
    int targetCell = tr * m + tc;

    if (gridDist[startCell] == -1) {
        return -1;
    }

    int startCost[4];
    getStartCosts(er, ec, sr, sc, startCost);

    struct Item {
        int f, g, state;

        bool operator>(const Item& other) const {
            if (f != other.f) {
                return f > other.f;
            }

            return g > other.g;
        }
    };

    vector<int> dist(n * m * 4, INF);

    priority_queue<
        Item,
        vector<Item>,
        greater<Item>
    > pq;

    for (int d = 0; d < 4; ++d) {
        if (startCost[d] < 0) {
            continue;
        }

        int state = startCell * 4 + d;

        dist[state] = startCost[d];

        pq.push({
            startCost[d] + heuristic(startCell, d, gridDist),
            startCost[d],
            state
        });
    }

    while (!pq.empty()) {
        Item cur = pq.top();
        pq.pop();

        if (cur.g != dist[cur.state]) {
            continue;
        }

        int cell = cur.state / 4;
        int dir = cur.state % 4;

        if (cell == targetCell) {
            return cur.g;
        }

        int r = cell / m;
        int c = cell % m;

        // Reposition the empty cell.
        for (int nd = 0; nd < 4; ++nd) {
            if (nd == dir) {
                continue;
            }

            int w = reposition[r][c][dir][nd];

            if (w < 0) {
                continue;
            }

            int nextState = cell * 4 + nd;
            int nextDist = cur.g + w;

            if (nextDist < dist[nextState]) {
                dist[nextState] = nextDist;

                int f = nextDist + heuristic(cell, nd, gridDist);

                pq.push({f, nextDist, nextState});
            }
        }

        // Move Cao Cao into the empty cell.
        int nr = r + DX[dir];
        int nc = c + DY[dir];

        int nextCell = nr * m + nc;
        int nextDir = OPP[dir];

        int nextState = nextCell * 4 + nextDir;
        int nextDist = cur.g + 1;

        if (nextDist < dist[nextState]) {
            dist[nextState] = nextDist;

            int f = nextDist +
                    heuristic(nextCell, nextDir, gridDist);

            pq.push({f, nextDist, nextState});
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> n >> m >> K >> Q;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> board[i][j];
        }
    }

    // Invalid transitions must never have cost zero.
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            for (int d = 0; d < 4; ++d) {
                for (int e = 0; e < 4; ++e) {
                    reposition[r][c][d][e] = -1;
                }
            }
        }
    }

    preprocess();

    while (Q--) {
        int er, ec, sr, sc, tr, tc;

        cin >> er >> ec >> sr >> sc >> tr >> tc;

        --er;
        --ec;
        --sr;
        --sc;
        --tr;
        --tc;

        cout << solveQuery(er, ec, sr, sc, tr, tc) << '\n';
    }

    return 0;
}
