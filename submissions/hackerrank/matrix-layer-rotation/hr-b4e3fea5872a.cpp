#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'matrixRotation' function below.
 *
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY matrix
 *  2. INTEGER r
 */

void matrixRotation(vector<vector<int>> matrix, int r) {
    int n = matrix.size();
    int m = matrix[0].size();

    int layers = min(n, m) / 2;

    for (int layer = 0; layer < layers; layer++) {
        vector<int> v;

        int top = layer;
        int bottom = n - layer - 1;
        int left = layer;
        int right = m - layer - 1;

        for (int j = left; j <= right; j++)
            v.push_back(matrix[top][j]);

        for (int i = top + 1; i <= bottom; i++)
            v.push_back(matrix[i][right]);

        for (int j = right - 1; j >= left; j--)
            v.push_back(matrix[bottom][j]);

        for (int i = bottom - 1; i > top; i--)
            v.push_back(matrix[i][left]);

        int len = v.size();
        int shift = r % len;

        rotate(v.begin(), v.begin() + shift, v.end());

        int k = 0;

        for (int j = left; j <= right; j++)
            matrix[top][j] = v[k++];

        for (int i = top + 1; i <= bottom; i++)
            matrix[i][right] = v[k++];

        for (int j = right - 1; j >= left; j--)
            matrix[bottom][j] = v[k++];

        for (int i = bottom - 1; i > top; i--)
            matrix[i][left] = v[k++];
    }

    for (auto &row : matrix) {
        for (int x : row)
            cout << x << ' ';
        cout << '\n';
    }
}

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int m = stoi(first_multiple_input[0]);

    int n = stoi(first_multiple_input[1]);

    int r = stoi(first_multiple_input[2]);

    vector<vector<int>> matrix(m);

    for (int i = 0; i < m; i++) {
        matrix[i].resize(n);

        string matrix_row_temp_temp;
        getline(cin, matrix_row_temp_temp);

        vector<string> matrix_row_temp = split(rtrim(matrix_row_temp_temp));

        for (int j = 0; j < n; j++) {
            int matrix_row_item = stoi(matrix_row_temp[j]);

            matrix[i][j] = matrix_row_item;
        }
    }

    matrixRotation(matrix, r);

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
