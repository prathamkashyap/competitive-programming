#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

ll modPow(ll a, ll e) {
    ll res = 1;

    while (e > 0) {
        if (e & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        e >>= 1;
    }

    return res;
}

ll modInverse(ll x) {
    return modPow(x, MOD - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll R;

    cin >> N >> R;

    vector<vector<int>> graph(N + 1);

    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // ------------------------------------------------------------
    // Root the tree at node 1.
    // ------------------------------------------------------------

    vector<int> parent(N + 1, -1);
    vector<int> depth(N + 1, 0);
    vector<int> order;
    order.reserve(N);

    parent[1] = 0;

    vector<int> stack;
    stack.push_back(1);

    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();

        order.push_back(u);

        for (int v : graph[u]) {
            if (v == parent[u])
                continue;

            parent[v] = u;
            depth[v] = depth[u] + 1;
            stack.push_back(v);
        }
    }

    // ------------------------------------------------------------
    // Binary lifting for LCA.
    // ------------------------------------------------------------

    int LOG = 1;

    while ((1 << LOG) <= N)
        LOG++;

    vector<vector<int>> up(LOG, vector<int>(N + 1, 0));

    for (int i = 1; i <= N; i++)
        up[0][i] = parent[i];

    for (int j = 1; j < LOG; j++) {
        for (int i = 1; i <= N; i++)
            up[j][i] = up[j - 1][up[j - 1][i]];
    }

    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v])
            swap(u, v);

        int diff = depth[u] - depth[v];

        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j))
                u = up[j][u];
        }

        if (u == v)
            return u;

        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][u] != up[j][v]) {
                u = up[j][u];
                v = up[j][v];
            }
        }

        return parent[u];
    };

    // ------------------------------------------------------------
    // Powers of R and inverse powers of R.
    // ------------------------------------------------------------

    vector<ll> powR(N + 1, 1);
    vector<ll> invPowR(N + 1, 1);

    for (int i = 1; i <= N; i++)
        powR[i] = powR[i - 1] * (R % MOD) % MOD;

    ll invR = modInverse(R % MOD);

    for (int i = 1; i <= N; i++)
        invPowR[i] = invPowR[i - 1] * invR % MOD;

    // ------------------------------------------------------------
    // Six difference arrays:
    //
    // 0,1,2 -> coefficients of
    //          R^(-depth) * (c0 + c1*depth + c2*depth^2)
    //
    // 3,4,5 -> coefficients of
    //          R^( depth) * (c0 + c1*depth + c2*depth^2)
    // ------------------------------------------------------------

    vector<array<ll, 6>> diff(N + 1);

    for (auto &x : diff)
        x.fill(0);

    int U, Q;
    cin >> U >> Q;

    auto addDiff = [&](int node, int type, ll value) {
        if (node < 1 || node > N)
            return;

        value %= MOD;

        if (value < 0)
            value += MOD;

        diff[node][type] += value;

        if (diff[node][type] >= MOD)
            diff[node][type] -= MOD;
    };

    auto subDiff = [&](int node, int type, ll value) {
        if (node < 1 || node > N)
            return;

        value %= MOD;

        if (value < 0)
            value += MOD;

        diff[node][type] -= value;

        if (diff[node][type] < 0)
            diff[node][type] += MOD;
    };

    // ------------------------------------------------------------
    // Process all updates offline.
    // ------------------------------------------------------------

    for (int query = 0; query < U; query++) {
        ll a1, d1, a2, d2;
        int A, B;

        cin >> a1 >> d1 >> a2 >> d2 >> A >> B;

        int C = lca(A, B);
        int Cp = parent[C];

        ll dA = depth[A];
        ll dB = depth[B];
        ll dC = depth[C];

        /*
            (a1 + z*d1)(a2 + z*d2)
            = a1*a2
              + (a1*d2 + d1*a2)z
              + d1*d2*z^2
        */

        ll f0 = (a1 % MOD) * (a2 % MOD) % MOD;

        ll f1 =
            ((a1 % MOD) * (d2 % MOD) +
             (d1 % MOD) * (a2 % MOD)) % MOD;

        ll f2 =
            (d1 % MOD) * (d2 % MOD) % MOD;

        // --------------------------------------------------------
        // Part A: path A -> C
        //
        // z = dA - depth[u]
        //
        // R^z = R^dA * R^(-depth[u])
        // --------------------------------------------------------

        ll p = powR[dA];

        ll daMod = dA % MOD;
        ll da2 = daMod * daMod % MOD;

        ll A0 =
            (f0 +
             f1 * daMod % MOD +
             f2 * da2 % MOD) % MOD;

        ll A1 =
            (-f1 -
             2LL * f2 % MOD * daMod) % MOD;

        if (A1 < 0)
            A1 += MOD;

        ll A2 = f2;

        A0 = A0 * p % MOD;
        A1 = A1 * p % MOD;
        A2 = A2 * p % MOD;

        // A -> C inclusive.
        addDiff(A, 0, A0);
        addDiff(A, 1, A1);
        addDiff(A, 2, A2);

        if (Cp != 0) {
            subDiff(Cp, 0, A0);
            subDiff(Cp, 1, A1);
            subDiff(Cp, 2, A2);
        }

        // --------------------------------------------------------
        // Part B: B -> child(C)
        //
        // z = depth[u] + e
        // e = dA - 2*dC
        //
        // R^z = R^e * R^depth[u]
        // --------------------------------------------------------

        ll e = dA - 2LL * dC;

        ll q;

        if (e >= 0)
            q = powR[e];
        else
            q = invPowR[-e];

        ll eMod = e % MOD;

        if (eMod < 0)
            eMod += MOD;

        ll e2 = eMod * eMod % MOD;

        ll B0 =
            (f0 +
             f1 * eMod % MOD +
             f2 * e2 % MOD) % MOD;

        ll B1 =
            (f1 +
             2LL * f2 % MOD * eMod) % MOD;

        ll B2 = f2;

        B0 = B0 * q % MOD;
        B1 = B1 * q % MOD;
        B2 = B2 * q % MOD;

        // B -> child(C), represented as B -> C with difference.
        addDiff(B, 3, B0);
        addDiff(B, 4, B1);
        addDiff(B, 5, B2);

        subDiff(C, 3, B0);
        subDiff(C, 4, B1);
        subDiff(C, 5, B2);
    }

    // ------------------------------------------------------------
    // Accumulate tree differences upward.
    // ------------------------------------------------------------

    for (int i = N - 1; i > 0; i--) {
        int u = order[i];
        int p = parent[u];

        for (int t = 0; t < 6; t++) {
            diff[p][t] += diff[u][t];

            if (diff[p][t] >= MOD)
                diff[p][t] -= MOD;
        }
    }

    // ------------------------------------------------------------
    // Calculate final value of every node.
    // ------------------------------------------------------------

    vector<ll> value(N + 1, 0);

    for (int u = 1; u <= N; u++) {
        ll d = depth[u] % MOD;
        ll d2 = d * d % MOD;

        ll negPart =
            diff[u][0] +
            diff[u][1] * d % MOD +
            diff[u][2] * d2 % MOD;

        negPart %= MOD;
        negPart = negPart * invPowR[depth[u]] % MOD;

        ll posPart =
            diff[u][3] +
            diff[u][4] * d % MOD +
            diff[u][5] * d2 % MOD;

        posPart %= MOD;
        posPart = posPart * powR[depth[u]] % MOD;

        value[u] = (negPart + posPart) % MOD;
    }

    // ------------------------------------------------------------
    // Prefix sum from root to each node.
    // ------------------------------------------------------------

    vector<ll> pref(N + 1, 0);

    for (int i = 0; i < N; i++) {
        int u = order[i];

        pref[u] = (pref[parent[u]] + value[u]) % MOD;
    }

    // ------------------------------------------------------------
    // Answer path queries.
    // ------------------------------------------------------------

    while (Q--) {
        int A, B;
        cin >> A >> B;

        int C = lca(A, B);

        ll answer =
            pref[A] +
            pref[B] -
            value[C];

        answer %= MOD;

        if (C != 1)
            answer -= 2LL * pref[parent[C]] % MOD;

        answer %= MOD;

        if (answer < 0)
            answer += MOD;

        cout << answer << '\n';
    }

    return 0;
}
