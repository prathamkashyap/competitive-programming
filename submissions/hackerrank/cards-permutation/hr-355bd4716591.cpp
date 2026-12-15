#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts INTEGER_ARRAY x as parameter.
 */

const long long MOD = 1000000007LL;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, int value) {
        for (int i = idx; i <= n; i += i & -i) {
            bit[i] += value;
        }
    }

    long long sum(int idx) const {
        long long res = 0;
        for (int i = idx; i > 0; i -= i & -i) {
            res += bit[i];
        }
        return res;
    }
};

long solve(vector<int> x) {
    int n = (int)x.size();

    vector<bool> present(n + 1, false);

    for (int v : x) {
        if (v != 0) {
            present[v] = true;
        }
    }

    vector<int> missing;

    for (int v = 1; v <= n; v++) {
        if (!present[v]) {
            missing.push_back(v);
        }
    }

    int m = (int)missing.size();

    vector<long long> fact(n + 1, 1);

    for (int i = 1; i <= n; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    long long sumMissing = 0;

    for (int v : missing) {
        sumMissing = (sumMissing + v - 1) % MOD;
    }

    Fenwick bit(n);

    // Every valid completion contributes 1 to its rank.
    long long ans = fact[m];

    // Number of unknown positions already processed.
    long long k = 0;

    // Sum, over previous fixed values, of missing values
    // greater than each such fixed value.
    long long pre = 0;

    for (int i = 0; i < n; i++) {
        long long tmp = 0;

        if (x[i] == 0) {
            // Contribution when this position receives a
            // value from the missing set.
            tmp = sumMissing * fact[m - 1] % MOD;
            tmp = (tmp - pre * fact[m - 1] % MOD + MOD) % MOD;

            if (m >= 2) {
                long long pairs = 1LL * m * (m - 1) / 2 % MOD;
                long long correction = pairs * fact[m - 2] % MOD;
                correction = correction * k % MOD;

                tmp = (tmp - correction + MOD) % MOD;
            }

            ans = (ans + tmp * fact[n - i - 1]) % MOD;
            k++;
        } else {
            int v = x[i];

            // Previously fixed values smaller than v.
            long long usedSmaller = bit.sum(v - 1);

            tmp = 1LL * (v - 1) * fact[m] % MOD;
            tmp = (tmp - usedSmaller * fact[m] % MOD + MOD) % MOD;

            if (m >= 1) {
                long long missingLess =
                    lower_bound(missing.begin(), missing.end(), v)
                    - missing.begin();

                long long correction = missingLess * k % MOD;
                correction = correction * fact[m - 1] % MOD;

                tmp = (tmp - correction + MOD) % MOD;
            }

            ans = (ans + tmp * fact[n - i - 1]) % MOD;

            bit.add(v, 1);

            long long missingGreater =
                missing.end()
                - upper_bound(missing.begin(), missing.end(), v);

            pre = (pre + missingGreater) % MOD;
        }
    }

    return (long)(ans % MOD);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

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

    long result = solve(a);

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
