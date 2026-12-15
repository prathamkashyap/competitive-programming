#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <unordered_map>
#include <vector>

using namespace std;
using ll = long long;

// ---------- Modular arithmetic and primality testing ----------

ll modPow(ll a, ll e, ll mod) {
    ll result = 1;

    while (e > 0) {
        if (e & 1LL) {
            result = result * a % mod;
        }

        a = a * a % mod;
        e >>= 1LL;
    }

    return result;
}

bool isPrime(ll n) {
    if (n < 2) return false;

    for (ll p : {2LL, 3LL, 5LL, 7LL, 11LL}) {
        if (n % p == 0) return n == p;
    }

    ll d = n - 1;
    int s = 0;

    while ((d & 1LL) == 0) {
        d >>= 1LL;
        ++s;
    }

    for (ll a : {2LL, 3LL, 5LL, 7LL, 11LL}) {
        if (a % n == 0) continue;

        ll x = modPow(a, d, n);

        if (x == 1 || x == n - 1) continue;

        bool composite = true;

        for (int r = 1; r < s; ++r) {
            x = x * x % n;

            if (x == n - 1) {
                composite = false;
                break;
            }
        }

        if (composite) return false;
    }

    return true;
}

// ---------- Pollard-Rho factorization ----------

ll pollardRho(ll n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;

    static mt19937_64 rng(
        chrono::steady_clock::now().time_since_epoch().count()
    );

    while (true) {
        ll c = uniform_int_distribution<ll>(1, n - 1)(rng);
        ll x = uniform_int_distribution<ll>(0, n - 1)(rng);
        ll y = x;
        ll d = 1;

        auto f = [&](ll v) -> ll {
            return (v * v + c) % n;
        };

        while (d == 1) {
            x = f(x);
            y = f(f(y));

            ll diff = (x > y) ? x - y : y - x;
            d = __gcd(diff, n);
        }

        if (d != n) return d;
    }
}

void factorRec(ll n, vector<int>& factors) {
    if (n == 1) return;

    if (isPrime(n)) {
        factors.push_back(static_cast<int>(n));
        return;
    }

    ll d = pollardRho(n);

    factorRec(d, factors);
    factorRec(n / d, factors);
}

vector<int> sieveSmallPrimes() {
    const int LIMIT = 1000;

    vector<bool> prime(LIMIT + 1, true);
    prime[0] = prime[1] = false;

    for (int i = 2; i * i <= LIMIT; ++i) {
        if (prime[i]) {
            for (int j = i * i; j <= LIMIT; j += i) {
                prime[j] = false;
            }
        }
    }

    vector<int> primes;

    for (int i = 2; i <= LIMIT; ++i) {
        if (prime[i]) primes.push_back(i);
    }

    return primes;
}

vector<int> primeFactors(
    int value,
    const vector<int>& smallPrimes
) {
    if (value <= 1) return {};

    if (isPrime(value)) return {value};

    int x = value;
    vector<int> factors;

    for (int p : smallPrimes) {
        if (1LL * p * p > x) break;

        if (x % p == 0) {
            factors.push_back(p);

            do {
                x /= p;
            } while (x % p == 0);

            if (x > 1 && isPrime(x)) {
                factors.push_back(x);
                return factors;
            }
        }
    }

    if (x > 1) {
        factorRec(x, factors);
    }

    sort(factors.begin(), factors.end());

    factors.erase(
        unique(factors.begin(), factors.end()),
        factors.end()
    );

    return factors;
}

// ---------- Dinic's maximum-flow algorithm ----------

class Dinic {
public:
    struct Edge {
        int to;
        int rev;
        int cap;
    };

    vector<vector<Edge>> graph;
    vector<int> level;
    vector<int> ptr;

    explicit Dinic(int n)
        : graph(n), level(n), ptr(n) {}

    void addEdge(int u, int v, int cap) {
        Edge forward{
            v,
            static_cast<int>(graph[v].size()),
            cap
        };

        Edge reverse{
            u,
            static_cast<int>(graph[u].size()),
            0
        };

        graph[u].push_back(forward);
        graph[v].push_back(reverse);
    }

    bool bfs(int source, int sink) {
        fill(level.begin(), level.end(), -1);

        queue<int> q;
        q.push(source);
        level[source] = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const Edge& e : graph[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }

        return level[sink] != -1;
    }

    int dfs(int u, int sink, int flow) {
        if (u == sink || flow == 0) return flow;

        for (int& i = ptr[u];
             i < static_cast<int>(graph[u].size());
             ++i) {
            Edge& e = graph[u][i];

            if (e.cap == 0 || level[e.to] != level[u] + 1) {
                continue;
            }

            int pushed = dfs(
                e.to,
                sink,
                min(flow, e.cap)
            );

            if (pushed > 0) {
                e.cap -= pushed;
                graph[e.to][e.rev].cap += pushed;
                return pushed;
            }
        }

        return 0;
    }

    int maxFlow(int source, int sink) {
        int flow = 0;

        while (bfs(source, sink)) {
            fill(ptr.begin(), ptr.end(), 0);

            while (true) {
                int pushed = dfs(source, sink, 1000000000);

                if (pushed == 0) break;

                flow += pushed;
            }
        }

        return flow;
    }
};

// ---------- Required solution function ----------

int computerGame(vector<int> a, vector<int> b) {
    int n = static_cast<int>(a.size());

    vector<int> smallPrimes = sieveSmallPrimes();

    vector<vector<int>> factorsA(n);
    vector<vector<int>> factorsB(n);

    // Cache factorizations of repeated values.
    unordered_map<int, vector<int>> factorCache;
    factorCache.reserve(2 * n);
    factorCache.max_load_factor(0.7f);

    auto getFactors = [&](int value) -> const vector<int>& {
        auto it = factorCache.find(value);

        if (it != factorCache.end()) {
            return it->second;
        }

        vector<int> factors = primeFactors(value, smallPrimes);

        auto inserted = factorCache.emplace(
            value, move(factors)
        );

        return inserted.first->second;
    };

    // Only primes appearing in A need prime nodes.
    unordered_map<int, int> primeId;
    primeId.reserve(2 * n);
    primeId.max_load_factor(0.7f);

    for (int i = 0; i < n; ++i) {
        factorsA[i] = getFactors(a[i]);

        for (int p : factorsA[i]) {
            if (primeId.find(p) == primeId.end()) {
                int id = static_cast<int>(primeId.size());
                primeId.emplace(p, id);
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        factorsB[i] = getFactors(b[i]);
    }

    // Network:
    // source -> A elements -> prime factors
    //         -> B elements -> sink.
    int source = 0;
    int aBase = 1;
    int primeBase = aBase + n;
    int bBase = primeBase + static_cast<int>(primeId.size());
    int sink = bBase + n;

    Dinic dinic(sink + 1);

    // Each A element can be matched at most once.
    for (int i = 0; i < n; ++i) {
        int ai = aBase + i;

        dinic.addEdge(source, ai, 1);

        for (int p : factorsA[i]) {
            dinic.addEdge(
                ai,
                primeBase + primeId[p],
                1
            );
        }
    }

    // Each B element can be matched at most once.
    for (int i = 0; i < n; ++i) {
        int bi = bBase + i;

        dinic.addEdge(bi, sink, 1);

        for (int p : factorsB[i]) {
            auto it = primeId.find(p);

            if (it != primeId.end()) {
                dinic.addEdge(
                    primeBase + it->second,
                    bi,
                    1
                );
            }
        }
    }

    return dinic.maxFlow(source, sink);
}

// ---------- Complete standalone main ----------

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), b(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    cout << computerGame(a, b) << '\n';

    return 0;
}
