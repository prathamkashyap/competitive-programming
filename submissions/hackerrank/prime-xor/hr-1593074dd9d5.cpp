#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'primeXor' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY a as parameter.
 */

int primeXor(vector<int> a) {
    const int MOD = 1000000007;
    const int MAXX = 8192;

    vector<int> freq(MAXX, 0);

    for (int x : a)
        freq[x]++;

    vector<bool> isPrime(MAXX, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i * i < MAXX; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < MAXX; j += i)
                isPrime[j] = false;
        }
    }

    vector<long long> dp(MAXX, 0);
    dp[0] = 1;

    for (int x = 0; x < MAXX; x++) {
        if (freq[x] == 0)
            continue;

        long long even = freq[x] / 2 + 1;
        long long odd = (freq[x] + 1) / 2;

        vector<long long> ndp(MAXX, 0);

        for (int mask = 0; mask < MAXX; mask++) {
            if (dp[mask] == 0)
                continue;

            // Choose an even number of x's:
            // 0, 2, 4, ...
            ndp[mask] = (ndp[mask] + dp[mask] * even) % MOD;

            // Choose an odd number of x's:
            // 1, 3, 5, ...
            ndp[mask ^ x] =
                (ndp[mask ^ x] + dp[mask] * odd) % MOD;
        }

        dp.swap(ndp);
    }

    long long ans = 0;

    for (int x = 2; x < MAXX; x++) {
        if (isPrime[x])
            ans = (ans + dp[x]) % MOD;
    }

    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string a_temp_temp;
        getline(cin, a_temp_temp);

        vector<string> a_temp = split(rtrim(a_temp_temp));

        vector<int> a(n);

        for (int i = 0; i < n; i++) {
            int a_item = stoi(a_temp[i]);

            a[i] = a_item;
        }

        int result = primeXor(a);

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
