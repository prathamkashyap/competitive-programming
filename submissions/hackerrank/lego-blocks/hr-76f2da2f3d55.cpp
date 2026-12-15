#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'legoBlocks' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int legoBlocks(int n, int m) {
    const long long MOD = 1000000007;

    vector<long long> row(m + 1, 0);
    row[0] = 1;

    for (int i = 1; i <= m; i++) {
        for (int len = 1; len <= 4; len++) {
            if (i >= len)
                row[i] = (row[i] + row[i - len]) % MOD;
        }
    }

    vector<long long> total(m + 1, 1);

    for (int i = 1; i <= m; i++) {
        total[i] = 1;

        for (int j = 0; j < n; j++)
            total[i] = total[i] * row[i] % MOD;
    }

    vector<long long> solid(m + 1, 0);

    for (int i = 1; i <= m; i++) {
        solid[i] = total[i];

        for (int j = 1; j < i; j++) {
            solid[i] = (solid[i] -
                        solid[j] * total[i - j]) % MOD;

            if (solid[i] < 0)
                solid[i] += MOD;
        }
    }

    return solid[m];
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

        int result = legoBlocks(n, m);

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
