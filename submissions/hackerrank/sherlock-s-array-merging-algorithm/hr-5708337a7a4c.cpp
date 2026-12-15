#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'arrayMerging' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY m as parameter.
 */

int arrayMerging(vector<int> m) {
    const long long MOD = 1000000007LL;

    int n = m.size();

    vector<long long> fact(n + 1, 1), invFact(n + 1, 1);

    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % MOD;

    auto modPow = [&](long long a, long long e) {
        long long res = 1;

        while (e) {
            if (e & 1)
                res = res * a % MOD;

            a = a * a % MOD;
            e >>= 1;
        }

        return res;
    };

    invFact[n] = modPow(fact[n], MOD - 2);

    for (int i = n; i >= 1; i--)
        invFact[i - 1] = invFact[i] * i % MOD;

    // runStart[i] = start index of the increasing run containing i
    vector<int> runStart(n);

    runStart[0] = 0;

    for (int i = 1; i < n; i++) {
        if (m[i] > m[i - 1])
            runStart[i] = runStart[i - 1];
        else
            runStart[i] = i;
    }

    // longest increasing suffix starting at each position
    vector<int> limit(n);

    limit[n - 1] = 1;

    for (int i = n - 2; i >= 0; i--) {
        if (m[i] < m[i + 1])
            limit[i] = limit[i + 1] + 1;
        else
            limit[i] = 1;
    }

    vector<vector<int>> memo(n + 1, vector<int>(n + 1, -1));

    auto perm = [&](int a, int b) -> long long {
        if (b < 0 || b > a)
            return 0;

        return fact[a] * invFact[a - b] % MOD;
    };

    function<int(int, int)> solve = [&](int pos, int last) -> int {
        if (pos >= n)
            return 1;

        int &res = memo[pos][last];

        if (res != -1)
            return res;

        res = 0;

        int maxLen = min(last, limit[pos]);

        for (int len = 1; len <= maxLen; len++) {
            if (pos + len > n)
                break;

            if (runStart[pos + len - 1] != runStart[pos])
                break;

            long long ways = perm(last, len);

            if (pos == 0)
                ways = 1;

            ways = ways * solve(pos + len, len) % MOD;

            res = (res + ways) % MOD;
        }

        return res;
    };

    return solve(0, n);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string m_count_temp;
    getline(cin, m_count_temp);

    int m_count = stoi(ltrim(rtrim(m_count_temp)));

    string m_temp_temp;
    getline(cin, m_temp_temp);

    vector<string> m_temp = split(rtrim(m_temp_temp));

    vector<int> m(m_count);

    for (int i = 0; i < m_count; i++) {
        int m_item = stoi(m_temp[i]);

        m[i] = m_item;
    }

    int result = arrayMerging(m);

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
