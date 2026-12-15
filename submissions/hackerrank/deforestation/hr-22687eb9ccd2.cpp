#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'deforestation' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY tree
 */

string deforestation(int n, vector<vector<int>> tree) {
    vector<vector<int>> adj(n + 1);

    for (auto &e : tree) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }

    function<int(int, int)> dfs = [&](int node, int parent) {
        int grundy = 0;

        for (int child : adj[node]) {
            if (child != parent)
                grundy ^= (dfs(child, node) + 1);
        }

        return grundy;
    };

    return dfs(1, -1) ? "Alice" : "Bob";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> tree(n - 1);

        for (int i = 0; i < n - 1; i++) {
            tree[i].resize(2);

            string tree_row_temp_temp;
            getline(cin, tree_row_temp_temp);

            vector<string> tree_row_temp = split(rtrim(tree_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int tree_row_item = stoi(tree_row_temp[j]);

                tree[i][j] = tree_row_item;
            }
        }

        string result = deforestation(n, tree);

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
