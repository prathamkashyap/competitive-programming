#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'matrixLand' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY A as parameter.
 */

int matrixLand(vector<vector<int>> A) {
    int n = A.size();
    int m = A[0].size();

    vector<long long> pre(m), cur(m), left(m), right(m);

    auto process = [&](int row) {
        long long val = 0;

        for (int j = 0; j < m; j++) {
            left[j] = val;
            val += A[row][j];
            val = max(0LL, val);
        }

        val = 0;

        for (int j = m - 1; j >= 0; j--) {
            right[j] = val;
            val += A[row][j];
            val = max(0LL, val);
        }

        cur[0] = pre[0] + A[row][0] + right[0];

        long long best = pre[0];
        long long sum = A[row][0];

        for (int j = 1; j < m; j++) {
            long long usePre = best + sum + A[row][j] + right[j];
            long long useCur = left[j] + pre[j] + A[row][j] + right[j];

            cur[j] = max(usePre, useCur);

            best = max(best, pre[j] + left[j] - sum);
            sum += A[row][j];
        }

        cur[m - 1] = max(cur[m - 1],
                         pre[m - 1] + A[row][m - 1] + left[m - 1]);

        best = pre[m - 1];
        sum = A[row][m - 1];

        for (int j = m - 2; j >= 0; j--) {
            long long usePre = best + sum + A[row][j] + left[j];

            cur[j] = max(cur[j], usePre);

            best = max(best, pre[j] + right[j] - sum);
            sum += A[row][j];
        }
    };

    pre.assign(m, 0);
    process(0);

    for (int i = 1; i < n; i++) {
        swap(pre, cur);
        process(i);
    }

    return (int)*max_element(cur.begin(), cur.end());
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> A(n);

    for (int i = 0; i < n; i++) {
        A[i].resize(m);

        string A_row_temp_temp;
        getline(cin, A_row_temp_temp);

        vector<string> A_row_temp = split(rtrim(A_row_temp_temp));

        for (int j = 0; j < m; j++) {
            int A_row_item = stoi(A_row_temp[j]);

            A[i][j] = A_row_item;
        }
    }

    int result = matrixLand(A);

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
