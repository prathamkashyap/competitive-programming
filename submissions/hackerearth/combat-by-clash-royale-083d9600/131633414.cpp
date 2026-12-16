#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

using Matrix = vector<vector<ll>>;

Matrix multiply(const Matrix& a, const Matrix& b) {
    int n = a.size();
    Matrix c(n, vector<ll>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (a[i][k] == 0)
                continue;

            for (int j = 0; j < n; ++j) {
                if (b[k][j] == 0)
                    continue;

                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
            }
        }
    }

    return c;
}

Matrix power(Matrix a, ll n) {
    int m = a.size();
    Matrix res(m, vector<ll>(m, 0));

    for (int i = 0; i < m; ++i)
        res[i][i] = 1;

    while (n) {
        if (n & 1)
            res = multiply(res, a);

        a = multiply(a, a);
        n >>= 1;
    }

    return res;
}

vector<ll> multiply(const vector<ll>& v, const Matrix& a) {
    int m = v.size();
    vector<ll> res(m, 0);

    for (int i = 0; i < m; ++i) {
        if (v[i] == 0)
            continue;

        for (int j = 0; j < m; ++j) {
            if (a[i][j] == 0)
                continue;

            res[j] = (res[j] + v[i] * a[i][j]) % MOD;
        }
    }

    return res;
}

Matrix build(int m, int type) {
    Matrix a(m, vector<ll>(m, 0));

    vector<int> d;

    if (type == 0)
        d = {-1, 0, 1};
    else if (type == 1)
        d = {-2, 0, 2};
    else
        d = {-3, 0, 3};

    for (int i = 0; i < m; ++i) {
        for (int x : d) {
            int j = i + x;

            if (j >= 0 && j < m)
                a[i][j] = 1;
        }
    }

    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        ll n;
        int m;
        cin >> n >> m;

        Matrix t0 = build(m, 0);
        Matrix t1 = build(m, 1);
        Matrix t2 = build(m, 2);

        vector<ll> dp(m, 1);

        if (n == 1) {
            cout << m % MOD << '\n';
            continue;
        }

        Matrix cycle = multiply(multiply(t1, t2), t0);

        ll steps = n - 1;
        ll q = steps / 3;
        int r = steps % 3;

        cycle = power(cycle, q);
        dp = multiply(dp, cycle);

        if (r >= 1)
            dp = multiply(dp, t1);

        if (r >= 2)
            dp = multiply(dp, t2);

        ll ans = 0;

        for (ll x : dp)
            ans = (ans + x) % MOD;

        cout << ans << '\n';
    }

    return 0;
}