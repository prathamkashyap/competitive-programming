#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'chessboardGame' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts 2D_INTEGER_ARRAY coins as parameter.
 */

string chessboardGame(vector<vector<int>> coins) {
    static int grundy[16][16];
    static bool initialized = false;

    if (!initialized) {
        initialized = true;

        for (int sum = 2; sum <= 30; sum++) {
            for (int x = 1; x <= 15; x++) {
                int y = sum - x;

                if (y < 1 || y > 15)
                    continue;

                bool seen[8] = {};

                int moves[4][2] = {
                    {-2, 1},
                    {-2, -1},
                    {1, -2},
                    {-1, -2}
                };

                for (auto &move : moves) {
                    int nx = x + move[0];
                    int ny = y + move[1];

                    if (nx >= 1 && nx <= 15 &&
                        ny >= 1 && ny <= 15) {
                        seen[grundy[nx][ny]] = true;
                    }
                }

                int g = 0;

                while (seen[g])
                    g++;

                grundy[x][y] = g;
            }
        }
    }

    int xr = 0;

    for (const auto &coin : coins) {
        xr ^= grundy[coin[0]][coin[1]];
    }

    return xr ? "First" : "Second";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string k_temp;
        getline(cin, k_temp);

        int k = stoi(ltrim(rtrim(k_temp)));

        vector<vector<int>> coins(k);

        for (int i = 0; i < k; i++) {
            coins[i].resize(2);

            string coins_row_temp_temp;
            getline(cin, coins_row_temp_temp);

            vector<string> coins_row_temp = split(rtrim(coins_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int coins_row_item = stoi(coins_row_temp[j]);

                coins[i][j] = coins_row_item;
            }
        }

        string result = chessboardGame(coins);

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
