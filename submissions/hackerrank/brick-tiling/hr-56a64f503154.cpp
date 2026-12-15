#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'brickTiling' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY grid as parameter.
 */

int brickTiling(vector<string> grid) {
    const int MOD = 1000000007;

    int n = grid.size();
    int m = grid[0].size();
    int FULL = (1 << m) - 1;

    vector<int> blocked(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#')
                blocked[i] |= (1 << j);
        }
    }

    // Base L-tetromino:
    //
    // XXX
    // X
    //
    // Generate all rotations and reflections.
    vector<pair<int, int>> base = {
        {0, 0},
        {0, 1},
        {0, 2},
        {1, 0}
    };

    set<vector<pair<int, int>>> orientations;

    for (int flip = 0; flip < 2; flip++) {
        for (int rot = 0; rot < 4; rot++) {
            vector<pair<int, int>> shape;

            for (auto [x0, y0] : base) {
                int x = x0;
                int y = y0;

                if (flip)
                    y = -y;

                for (int k = 0; k < rot; k++) {
                    int nx = y;
                    int ny = -x;
                    x = nx;
                    y = ny;
                }

                shape.push_back({x, y});
            }

            int minX = 100;
            int minY = 100;

            for (auto [x, y] : shape) {
                minX = min(minX, x);
                minY = min(minY, y);
            }

            for (auto &[x, y] : shape) {
                x -= minX;
                y -= minY;
            }

            sort(shape.begin(), shape.end());
            orientations.insert(shape);
        }
    }

    /*
     * Anchor every orientation at every one of its cells.
     *
     * We only keep placements whose cells are on the current
     * row or future rows. This lets us always fill the first
     * empty cell in the current row.
     */
    vector<vector<pair<int, int>>> placements;

    set<vector<pair<int, int>>> seen;

    for (const auto &shape : orientations) {
        for (auto [ar, ac] : shape) {
            vector<pair<int, int>> placement;

            bool valid = true;

            for (auto [r, c] : shape) {
                int dr = r - ar;
                int dc = c - ac;

                if (dr < 0) {
                    valid = false;
                    break;
                }

                placement.push_back({dr, dc});
            }

            if (valid) {
                sort(placement.begin(), placement.end());

                if (seen.insert(placement).second)
                    placements.push_back(placement);
            }
        }
    }

    /*
     * State:
     *   row  = current row
     *   a    = occupied cells in current row
     *   b    = occupied cells in next row
     *   c    = occupied cells in row after next
     */
    vector<unordered_map<long long, int>> memo(n);

    function<int(int, int, int, int)> dfs =
        [&](int row, int a, int b, int c) -> int {

        if (row == n)
            return 1;

        long long key =
            (long long)a |
            ((long long)b << m) |
            ((long long)c << (2 * m));

        auto it = memo[row].find(key);

        if (it != memo[row].end())
            return it->second;

        // Current row completely filled.
        if (a == FULL) {
            if (row + 1 == n)
                return memo[row][key] = 1;

            int nextA = b;
            int nextB = c;
            int nextC = (row + 3 < n) ? blocked[row + 3] : 0;

            return memo[row][key] =
                dfs(row + 1, nextA, nextB, nextC);
        }

        // First empty cell.
        int col = 0;

        while (a & (1 << col))
            col++;

        long long ans = 0;

        for (const auto &placement : placements) {
            int masks[3] = {a, b, c};
            bool ok = true;

            for (auto [dr, dc] : placement) {
                int r = row + dr;
                int cc = col + dc;

                if (r >= n || cc < 0 || cc >= m) {
                    ok = false;
                    break;
                }

                int bit = 1 << cc;

                if (masks[dr] & bit) {
                    ok = false;
                    break;
                }

                masks[dr] |= bit;
            }

            if (ok) {
                ans += dfs(
                    row,
                    masks[0],
                    masks[1],
                    masks[2]
                );

                ans %= MOD;
            }
        }

        return memo[row][key] = ans;
    };

    int first = blocked[0];
    int second = (n > 1) ? blocked[1] : 0;
    int third = (n > 2) ? blocked[2] : 0;

    return dfs(0, first, second, third);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        vector<string> grid(n);

        for (int i = 0; i < n; i++) {
            string grid_item;
            getline(cin, grid_item);

            grid[i] = grid_item;
        }

        int result = brickTiling(grid);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
