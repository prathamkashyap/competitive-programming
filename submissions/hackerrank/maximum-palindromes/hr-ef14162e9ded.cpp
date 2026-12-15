#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'initialize' function below.
 *
 * The function accepts STRING s as parameter.
 */

const long long MOD = 1000000007LL;

vector<array<int, 26>> pref;
vector<long long> fact, invFact;

long long modPow(long long a, long long e) {
    long long res = 1;

    while (e > 0) {
        if (e & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        e >>= 1;
    }

    return res;
}

void initialize(string s) {
    int n = s.size();

    pref.assign(n + 1, {});
    
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i];
        pref[i + 1][s[i] - 'a']++;
    }

    fact.resize(n + 1);
    invFact.resize(n + 1);

    fact[0] = 1;

    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % MOD;

    invFact[n] = modPow(fact[n], MOD - 2);

    for (int i = n; i >= 1; i--)
        invFact[i - 1] = invFact[i] * i % MOD;
}

int answerQuery(int l, int r) {
    int odd = 0;
    int half = 0;
    long long ways = 1;

    for (int c = 0; c < 26; c++) {
        int cnt = pref[r][c] - pref[l - 1][c];

        if (cnt & 1)
            odd++;

        int pairs = cnt / 2;
        half += pairs;

        ways = ways * invFact[pairs] % MOD;
    }

    ways = ways * fact[half] % MOD;

    if (odd > 0)
        ways = ways * odd % MOD;

    return (int)ways;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    initialize(s);

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int l = stoi(first_multiple_input[0]);

        int r = stoi(first_multiple_input[1]);

        int result = answerQuery(l, r);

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
