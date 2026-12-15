#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'fibonacciModified' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER t1
 *  2. INTEGER t2
 *  3. INTEGER n
 */

using ll = long long;

const ll BASE = 1000000000LL;

vector<ll> addBig(const vector<ll>& a, const vector<ll>& b) {
    vector<ll> res;
    ll carry = 0;
    int n = max(a.size(), b.size());

    for (int i = 0; i < n || carry; i++) {
        ll cur = carry;

        if (i < (int)a.size())
            cur += a[i];

        if (i < (int)b.size())
            cur += b[i];

        res.push_back(cur % BASE);
        carry = cur / BASE;
    }

    return res;
}

vector<ll> subBig(const vector<ll>& a, const vector<ll>& b) {
    vector<ll> res(a.size());
    ll borrow = 0;

    for (int i = 0; i < (int)a.size(); i++) {
        ll cur = a[i] - borrow;

        if (i < (int)b.size())
            cur -= b[i];

        if (cur < 0) {
            cur += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }

        res[i] = cur;
    }

    while (res.size() > 1 && res.back() == 0)
        res.pop_back();

    return res;
}

void normalize(vector<ll>& a) {
    ll carry = 0;

    for (int i = 0; i < (int)a.size(); i++) {
        __int128 cur = (__int128)a[i] + carry;

        a[i] = (ll)(cur % BASE);
        carry = (ll)(cur / BASE);
    }

    while (carry) {
        a.push_back(carry % BASE);
        carry /= BASE;
    }

    while (a.size() > 1 && a.back() == 0)
        a.pop_back();
}

vector<ll> karatsuba(const vector<ll>& a, const vector<ll>& b) {
    int n = a.size();
    int m = b.size();

    if (n == 0 || m == 0)
        return {0};

    if (min(n, m) <= 32) {
        vector<ll> res(n + m, 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                res[i + j] += a[i] * b[j];

                if (res[i + j] >= (__int128)BASE * BASE) {
                    res[i + j + 1] += res[i + j] / BASE;
                    res[i + j] %= BASE;
                }
            }
        }

        normalize(res);
        return res;
    }

    int k = max(n, m) / 2;

    vector<ll> a0(a.begin(), a.begin() + min(k, n));
    vector<ll> a1(a.begin() + min(k, n), a.end());

    vector<ll> b0(b.begin(), b.begin() + min(k, m));
    vector<ll> b1(b.begin() + min(k, m), b.end());

    if (a0.empty()) a0.push_back(0);
    if (a1.empty()) a1.push_back(0);
    if (b0.empty()) b0.push_back(0);
    if (b1.empty()) b1.push_back(0);

    vector<ll> z0 = karatsuba(a0, b0);
    vector<ll> z2 = karatsuba(a1, b1);

    vector<ll> aSum = addBig(a0, a1);
    vector<ll> bSum = addBig(b0, b1);

    vector<ll> z1 = karatsuba(aSum, bSum);

    z1 = subBig(z1, z0);
    z1 = subBig(z1, z2);

    vector<ll> res(n + m + 2, 0);

    for (int i = 0; i < (int)z0.size(); i++)
        res[i] += z0[i];

    for (int i = 0; i < (int)z1.size(); i++)
        res[i + k] += z1[i];

    for (int i = 0; i < (int)z2.size(); i++)
        res[i + 2 * k] += z2[i];

    normalize(res);

    return res;
}

vector<ll> makeBig(ll x) {
    if (x == 0)
        return {0};

    vector<ll> res;

    while (x > 0) {
        res.push_back(x % BASE);
        x /= BASE;
    }

    return res;
}

string bigToString(const vector<ll>& a) {
    string res = to_string(a.back());

    for (int i = (int)a.size() - 2; i >= 0; i--) {
        string cur = to_string(a[i]);
        res += string(9 - cur.size(), '0');
        res += cur;
    }

    return res;
}

string fibonacciModified(int t1, int t2, int n) {
    if (n == 1)
        return to_string(t1);

    if (n == 2)
        return to_string(t2);

    vector<ll> a = makeBig(t1);
    vector<ll> b = makeBig(t2);

    for (int i = 3; i <= n; i++) {
        vector<ll> square = karatsuba(b, b);
        vector<ll> c = addBig(a, square);

        a = b;
        b = c;
    }

    return bigToString(b);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int t1 = stoi(first_multiple_input[0]);

    int t2 = stoi(first_multiple_input[1]);

    int n = stoi(first_multiple_input[2]);

    string result = fibonacciModified(t1, t2, n);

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
