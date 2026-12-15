#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'queensBoard' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY board as parameter.
 */

int queensBoard(vector<string> board) {
    const int MOD = 1000000007;

    int n = board.size();
    int m = board[0].size();

    static int good[50][32], sz[50], block[50];
    static int dp[50][1 << 15], nxt[1 << 15];

    memset(dp, -1, sizeof(dp));
    memset(nxt, -1, sizeof(nxt));

    auto spread = [&](auto&& self, int mask) -> int {
        if (nxt[mask] != -1) return nxt[mask];

        int res = 0;

        for (int i = 0; i < m; i++) {
            if ((mask & (1 << (3 * i))) && i)
                res |= 1 << (3 * i - 3);

            if (mask & (1 << (3 * i + 1)))
                res |= 1 << (3 * i + 1);

            if ((mask & (1 << (3 * i + 2))) && i + 1 < m)
                res |= 1 << (3 * i + 5);
        }

        return nxt[mask] = res;
    };

    for (int i = 0; i < n; i++) {
        sz[i] = 0;
        block[i] = 0;

        int blocked = 0;

        for (int j = 0; j < m; j++) {
            if (board[i][j] == '#') {
                blocked |= 1 << j;
                block[i] |= 7 << (3 * j);
            }
        }

        for (int mask = 0; mask < (1 << m); mask++) {
            if (mask & blocked)
                continue;

            bool ok = true;

            for (int j = 0; j < m && ok; j++) {
                if (!(mask & (1 << j)))
                    continue;

                for (int k = j + 1; k < m && board[i][k] != '#'; k++) {
                    if (mask & (1 << k)) {
                        ok = false;
                        break;
                    }
                }
            }

            if (!ok)
                continue;

            int attack = 0;

            for (int j = 0; j < m; j++)
                if (mask & (1 << j))
                    attack |= 7 << (3 * j);

            good[i][sz[i]++] = attack;
        }
    }

    function<int(int, int)> solve = [&](int row, int mask) {
        if (row == n)
            return 1;

        mask &= ~block[row];

        int &ans = dp[row][mask];
        if (ans != -1)
            return ans;

        ans = 0;

        for (int i = 0; i < sz[row]; i++) {
            if (!(good[row][i] & mask)) {
                ans += solve(row + 1, spread(spread, mask | good[row][i]));
                if (ans >= MOD)
                    ans -= MOD;
            }
        }

        return ans;
    };

    return (solve(0, 0) - 1 + MOD) % MOD;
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

        vector<string> board(n);

        for (int i = 0; i < n; i++) {
            string board_item;
            getline(cin, board_item);

            board[i] = board_item;
        }

        int result = queensBoard(board);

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
