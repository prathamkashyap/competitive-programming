#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'bobAndBen' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts 2D_INTEGER_ARRAY trees as parameter.
 */

string bobAndBen(vector<vector<int>> trees) {
    int xr = 0;

    for (auto &tree : trees) {
        int m = tree[0];

        if (m == 2)
            xr ^= 0;
        else if (m % 2 == 1)
            xr ^= 1;
        else
            xr ^= 2;
    }

    return xr ? "BOB" : "BEN";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string g_temp;
    getline(cin, g_temp);

    int g = stoi(ltrim(rtrim(g_temp)));

    for (int g_itr = 0; g_itr < g; g_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> trees(n);

        for (int i = 0; i < n; i++) {
            trees[i].resize(2);

            string trees_row_temp_temp;
            getline(cin, trees_row_temp_temp);

            vector<string> trees_row_temp = split(rtrim(trees_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int trees_row_item = stoi(trees_row_temp[j]);

                trees[i][j] = trees_row_item;
            }
        }

        string result = bobAndBen(trees);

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
