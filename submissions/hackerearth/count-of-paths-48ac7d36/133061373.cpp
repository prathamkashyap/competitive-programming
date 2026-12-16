#include <bits/stdc++.h>
using namespace std;

using u64 = uint64_t;
using u128 = __uint128_t;

const int MOD = 1000000007;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

u64 mul_mod(u64 a, u64 b, u64 mod) {
    return (u128)a * b % mod;
}

u64 pow_mod(u64 a, u64 d, u64 mod) {
    u64 res = 1;

    while (d) {
        if (d & 1) res = mul_mod(res, a, mod);
        a = mul_mod(a, a, mod);
        d >>= 1;
    }

    return res;
}

bool is_prime(u64 n) {
    if (n < 2) return false;

    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL,
                   17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }

    u64 d = n - 1, s = 0;

    while (!(d & 1)) {
        d >>= 1;
        ++s;
    }

    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL,
                   450775ULL, 9780504ULL, 1795265022ULL}) {

        if (a % n == 0) continue;

        u64 x = pow_mod(a % n, d, n);

        if (x == 1 || x == n - 1) continue;

        bool composite = true;

        for (u64 r = 1; r < s; r++) {
            x = mul_mod(x, x, n);

            if (x == n - 1) {
                composite = false;
                break;
            }
        }

        if (composite) return false;
    }

    return true;
}

u64 pollard_rho(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;

    while (true) {
        u64 c = uniform_int_distribution<u64>(1, n - 1)(rng);
        u64 x = uniform_int_distribution<u64>(0, n - 1)(rng);
        u64 y = x, d = 1;

        auto f = [&](u64 v) -> u64 {
            u64 z = mul_mod(v, v, n);
            return (u128(z) + c) % n;
        };

        while (d == 1) {
            x = f(x);
            y = f(f(y));

            u64 diff = x > y ? x - y : y - x;
            d = gcd(diff, n);
        }

        if (d != n) return d;
    }
}

void factor_rec(u64 n, vector<u64>& factors) {
    if (n == 1) return;

    if (is_prime(n)) {
        factors.push_back(n);
        return;
    }

    u64 d = pollard_rho(n);

    factor_rec(d, factors);
    factor_rec(n / d, factors);
}

struct Group {
    vector<int> dims, bases, stride;
    int size = 1;
};

Group make_group(const vector<int>& exponents, int mask, bool takeSet) {
    Group g;

    for (int i = 0; i < (int)exponents.size(); i++) {
        if (((mask >> i) & 1) == (int)takeSet) {
            g.dims.push_back(i);
            g.bases.push_back(exponents[i] + 1);
        }
    }

    g.stride.resize(g.bases.size());

    for (int i = 0; i < (int)g.bases.size(); i++) {
        g.stride[i] = g.size;
        g.size *= g.bases[i];
    }

    return g;
}

int group_index(const Group& g, const vector<int>& exp) {
    int idx = 0;

    for (int i = 0; i < (int)g.dims.size(); i++) {
        idx += exp[g.dims[i]] * g.stride[i];
    }

    return idx;
}

vector<vector<int>> build_multiples(const Group& g) {
    vector<vector<int>> lists(g.size);
    int k = g.dims.size();

    for (int idx = 0; idx < g.size; idx++) {
        vector<int> e(k);

        for (int j = 0; j < k; j++) {
            e[j] = (idx / g.stride[j]) % g.bases[j];
        }

        function<void(int, int)> dfs = [&](int pos, int off) {
            if (pos == k) {
                lists[idx].push_back(idx + off);
                return;
            }

            for (int q = 0; q < g.bases[pos] - e[pos]; q++) {
                dfs(pos + 1, off + q * g.stride[pos]);
            }
        };

        dfs(0, 0);
    }

    return lists;
}

vector<vector<int>> build_divisors(const Group& g) {
    vector<vector<int>> lists(g.size);
    int k = g.dims.size();

    for (int idx = 0; idx < g.size; idx++) {
        vector<int> e(k);

        for (int j = 0; j < k; j++) {
            e[j] = (idx / g.stride[j]) % g.bases[j];
        }

        function<void(int, int)> dfs = [&](int pos, int val) {
            if (pos == k) {
                lists[idx].push_back(val);
                return;
            }

            for (int q = 0; q <= e[pos]; q++) {
                dfs(pos + 1, val + q * g.stride[pos]);
            }
        };

        dfs(0, 0);
    }

    return lists;
}

struct NDFenwick {
    int k;
    vector<int> bases, stride, bit;

    NDFenwick(const vector<int>& exps) {
        k = exps.size();

        bases.resize(k);
        stride.resize(k);

        int total = 1;

        for (int i = 0; i < k; i++) {
            bases[i] = exps[i] + 1;
            stride[i] = total;
            total *= bases[i];
        }

        bit.assign(total, 0);
    }

    void add_rec(int dim, int idx, const vector<int>& coord, int val) {
        if (dim == k) {
            bit[idx] += val;

            if (bit[idx] >= MOD) bit[idx] -= MOD;
            return;
        }

        for (int i = coord[dim]; i <= bases[dim]; i += i & -i) {
            add_rec(dim + 1, idx + (i - 1) * stride[dim],
                    coord, val);
        }
    }

    int query_rec(int dim, int idx, const vector<int>& coord) const {
        if (dim == k) return bit[idx];

        int res = 0;

        for (int i = coord[dim]; i > 0; i -= i & -i) {
            res += query_rec(dim + 1, idx + (i - 1) * stride[dim],
                             coord);

            if (res >= MOD) res -= MOD;
        }

        return res;
    }

    void add(const vector<int>& exp, int val) {
        vector<int> coord(k);

        for (int i = 0; i < k; i++) {
            coord[i] = exp[i] + 1;
        }

        add_rec(0, 0, coord, val);
    }

    int query(const vector<int>& exp) const {
        vector<int> coord(k);

        for (int i = 0; i < k; i++) {
            coord[i] = exp[i] + 1;
        }

        return query_rec(0, 0, coord);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    u64 m;

    cin >> n >> m;

    vector<u64> a(n);

    for (auto& v : a) {
        cin >> v;
    }

    vector<u64> raw;
    factor_rec(m, raw);

    sort(raw.begin(), raw.end());

    vector<u64> primes;
    vector<int> maxExp;

    for (u64 p : raw) {
        if (primes.empty() || primes.back() != p) {
            primes.push_back(p);
            maxExp.push_back(1);
        } else {
            maxExp.back()++;
        }
    }

    int k = primes.size();

    long long totalDivs = 1;

    for (int e : maxExp) {
        totalDivs *= e + 1;
    }

    long long fenwickCost = 1;

    for (int e : maxExp) {
        int b = e + 1;
        int bits = 0;

        while (b) {
            bits++;
            b >>= 1;
        }

        fenwickCost *= bits;
    }

    long long bestSplitCost = LLONG_MAX;
    int bestMask = 0;

    int masks = 1 << k;

    for (int mask = 0; mask < masks; mask++) {
        long long dl = 1;

        for (int j = 0; j < k; j++) {
            if ((mask >> j) & 1) {
                dl *= maxExp[j] + 1;
            }
        }

        long long dr = totalDivs / dl;

        if (dl + dr < bestSplitCost) {
            bestSplitCost = dl + dr;
            bestMask = mask;
        }
    }

    vector<int> answer(n, 0);

    if (fenwickCost <= bestSplitCost) {
        NDFenwick fw(maxExp);

        for (int i = 0; i < n; i++) {
            vector<int> exp(k, 0);
            u64 v = a[i];

            for (int j = 0; j < k; j++) {
                while (v % primes[j] == 0) {
                    v /= primes[j];
                    exp[j]++;
                }
            }

            int dp = (i == 0 ? 1 : fw.query(exp));

            answer[i] = dp;
            fw.add(exp, dp);
        }
    } else {
        Group left = make_group(maxExp, bestMask, true);
        Group right = make_group(maxExp, bestMask, false);

        auto leftMult = build_multiples(left);
        auto rightDiv = build_divisors(right);

        vector<int> sums(totalDivs, 0);

        for (int i = 0; i < n; i++) {
            vector<int> exp(k, 0);
            u64 v = a[i];

            for (int j = 0; j < k; j++) {
                while (v % primes[j] == 0) {
                    v /= primes[j];
                    exp[j]++;
                }
            }

            int li = group_index(left, exp);
            int ri = group_index(right, exp);

            int dp = 0;

            if (i == 0) {
                dp = 1;
            } else {
                for (int r : rightDiv[ri]) {
                    dp += sums[li * right.size + r];

                    if (dp >= MOD) dp -= MOD;
                }
            }

            answer[i] = dp;

            for (int l : leftMult[li]) {
                int& cell = sums[l * right.size + ri];

                cell += dp;

                if (cell >= MOD) cell -= MOD;
            }
        }
    }

    for (int x : answer) {
        cout << x << '\n';
    }

    return 0;
}