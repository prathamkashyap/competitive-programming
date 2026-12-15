#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'twoPluses' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY grid as parameter.
 */

int twoPluses(vector<string> grid) {
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<int>> pluses;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != 'G')
                continue;

            int k = 0;

            while (i - k >= 0 && i + k < n &&
                   j - k >= 0 && j + k < m &&
                   grid[i - k][j] == 'G' &&
                   grid[i + k][j] == 'G' &&
                   grid[i][j - k] == 'G' &&
                   grid[i][j + k] == 'G') {

                vector<int> cells;

                for (int x = i - k; x <= i + k; x++)
                    cells.push_back(x * m + j);

                for (int y = j - k; y <= j + k; y++) {
                    if (y != j)
                        cells.push_back(i * m + y);
                }

                pluses.push_back(cells);
                k++;
            }
        }
    }

    int ans = 0;

    for (int i = 0; i < pluses.size(); i++) {
        for (int j = i + 1; j < pluses.size(); j++) {
            bool overlap = false;

            for (int a : pluses[i]) {
                for (int b : pluses[j]) {
                    if (a == b) {
                        overlap = true;
                        break;
                    }
                }

                if (overlap)
                    break;
            }

            if (!overlap)
                ans = max(ans,
                          (int)pluses[i].size() *
                          (int)pluses[j].size());
        }
    }

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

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

    int result = twoPluses(grid);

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
