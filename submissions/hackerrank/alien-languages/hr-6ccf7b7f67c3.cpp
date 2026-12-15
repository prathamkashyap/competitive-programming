#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'alienLanguages' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int alienLanguages(int n, int m) {
    const long long MOD = 100000007LL;

    vector<long long> v(n + 1, 0);

    // v[i] = number of letters j >= i for which 2*j > n
    for (int i = 0; i <= n; i++)
        v[i] = (2LL * i > n);

    for (int i = n - 1; i >= 0; i--)
        v[i] += v[i + 1];

    // c[k] = number of valid "blocks" of length k
    vector<long long> c;

    while (v[1] > 0) {
        c.push_back(v[1] % MOD);

        // Compress the valid transitions:
        // v[i] <- v[2*i]
        for (int i = 1; i <= n / 2; i++)
            v[i] = v[2 * i];

        for (int i = n / 2 + 1; i <= n; i++)
            v[i] = 0;

        for (int i = n - 1; i >= 0; i--)
            v[i] = (v[i] + v[i + 1]) % MOD;
    }

    int k = c.size();

    // f represents the DP for the current word length.
    vector<long long> f(k, 0);
    f[0] = 1;

    for (int len = 1; len <= m; len++) {
        long long first = 0;

        for (int i = 0; i < k; i++)
            first = (first + f[i] * c[i]) % MOD;

        for (int i = k - 1; i >= 1; i--)
            f[i] = f[i - 1];

        f[0] = first;
    }

    return (int)f[0];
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

        int result = alienLanguages(n, m);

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
