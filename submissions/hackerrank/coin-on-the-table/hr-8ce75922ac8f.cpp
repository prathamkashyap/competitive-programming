#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'coinOnTheTable' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. INTEGER k
 *  3. STRING_ARRAY board
 */

int coinOnTheTable(int m, int k, vector<string> board) {
    int n = board.size();
    const int INF = 1e9;

    int sr = 0, sc = 0;
    int tr = 0, tc = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] == '*') {
                tr = i;
                tc = j;
            }
        }
    }

    vector<vector<int>> dp(n, vector<int>(m, INF));
    dp[sr][sc] = 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    char dir[] = {'U', 'D', 'L', 'R'};

    int answer = INF;

    for (int step = 0; step <= k; step++) {
        answer = min(answer, dp[tr][tc]);

        if (step == k)
            break;

        vector<vector<int>> ndp(n, vector<int>(m, INF));

        // Once the coin reaches '*', it stays there permanently.
        ndp[tr][tc] = dp[tr][tc];

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < m; c++) {
                if (dp[r][c] == INF || (r == tr && c == tc))
                    continue;

                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr < 0 || nr >= n || nc < 0 || nc >= m)
                        continue;

                    int cost = (board[r][c] == dir[d]) ? 0 : 1;

                    ndp[nr][nc] = min(
                        ndp[nr][nc],
                        dp[r][c] + cost
                    );
                }
            }
        }

        dp.swap(ndp);
    }

    return answer == INF ? -1 : answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    vector<string> board(n);

    for (int i = 0; i < n; i++) {
        string board_item;
        getline(cin, board_item);

        board[i] = board_item;
    }

    int result = coinOnTheTable(m, k, board);

    fout << result << "\n";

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
