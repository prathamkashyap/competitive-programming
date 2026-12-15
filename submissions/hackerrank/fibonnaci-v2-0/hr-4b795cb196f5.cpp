#include <bits/stdc++.h>
using namespace std;

const long long BASE = 1000000000LL;

vector<long long> addBig(const vector<long long>& a,
                         const vector<long long>& b) {
    vector<long long> res;
    long long carry = 0;

    int n = max(a.size(), b.size());

    for (int i = 0; i < n || carry; i++) {
        long long cur = carry;

        if (i < (int)a.size())
            cur += a[i];

        if (i < (int)b.size())
            cur += b[i];

        res.push_back(cur % BASE);
        carry = cur / BASE;
    }

    return res;
}

vector<long long> multiplyBig(const vector<long long>& a,
                              const vector<long long>& b) {
    vector<long long> res(a.size() + b.size(), 0);

    for (int i = 0; i < (int)a.size(); i++) {
        for (int j = 0; j < (int)b.size(); j++) {
            __int128 cur =
                (__int128)a[i] * b[j] + res[i + j];

            res[i + j] = (long long)(cur % BASE);

            long long carry = (long long)(cur / BASE);

            int pos = i + j + 1;

            while (carry > 0) {
                __int128 next = (__int128)res[pos] + carry;

                res[pos] = (long long)(next % BASE);
                carry = (long long)(next / BASE);
                pos++;
            }
        }
    }

    while (res.size() > 1 && res.back() == 0)
        res.pop_back();

    return res;
}

vector<long long> makeBig(long long x) {
    if (x == 0)
        return {0};

    vector<long long> res;

    while (x > 0) {
        res.push_back(x % BASE);
        x /= BASE;
    }

    return res;
}

string toString(const vector<long long>& a) {
    string res = to_string(a.back());

    for (int i = (int)a.size() - 2; i >= 0; i--) {
        string part = to_string(a[i]);
        res += string(9 - part.size(), '0');
        res += part;
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long A, B;
    int N;

    cin >> A >> B >> N;

    vector<long long> a = makeBig(A);
    vector<long long> b = makeBig(B);

    if (N == 1) {
        cout << A << '\n';
        return 0;
    }

    if (N == 2) {
        cout << B << '\n';
        return 0;
    }

    for (int i = 3; i <= N; i++) {
        vector<long long> square = multiplyBig(b, b);
        vector<long long> c = addBig(square, a);

        a = b;
        b = c;
    }

    cout << toString(b) << '\n';

    return 0;
}
