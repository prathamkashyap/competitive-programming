#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

const int MOD = 1000000007;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    long long m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    // 1. Prime factorize m
    vector<pair<long long, int>> primes;
    long long temp = m;
    for (long long p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            int cnt = 0;
            while (temp % p == 0) {
                temp /= p;
                cnt++;
            }
            primes.push_back({p, cnt});
        }
    }
    if (temp > 1) {
        primes.push_back({temp, 1});
    }

    // 2. Partition prime factors into two balanced sets A and B
    // Sort descending by exponent + 1 for greedy balancing
    sort(primes.begin(), primes.end(), [](const auto& x, const auto& y) {
        return x.second > y.second;
    });

    vector<pair<long long, int>> groupA, groupB;
    long long prodA = 1, prodB = 1;
    for (auto& pr : primes) {
        if (prodA <= prodB) {
            groupA.push_back(pr);
            prodA *= (pr.second + 1);
        } else {
            groupB.push_back(pr);
            prodB *= (pr.second + 1);
        }
    }

    // Helper to generate all divisors of a group and map value -> index
    auto buildGroup = [](const vector<pair<long long, int>>& grp,
                         vector<long long>& divs,
                         unordered_map<long long, int>& id_map) {
        divs = {1};
        for (auto& pr : grp) {
            int sz = (int)divs.size();
            long long p_pow = 1;
            for (int e = 1; e <= pr.second; e++) {
                p_pow *= pr.first;
                for (int i = 0; i < sz; i++) {
                    divs.push_back(divs[i] * p_pow);
                }
            }
        }
        sort(divs.begin(), divs.end());
        for (int i = 0; i < (int)divs.size(); i++) {
            id_map[divs[i]] = i;
        }
    };

    vector<long long> divsA, divsB;
    unordered_map<long long, int> mapA, mapB;
    buildGroup(groupA, divsA, mapA);
    buildGroup(groupB, divsB, mapB);

    int szA = (int)divsA.size();
    int szB = (int)divsB.size();

    // Precompute divisors for every element in group A
    vector<vector<int>> subDivsA(szA);
    for (int i = 0; i < szA; i++) {
        for (int j = 0; j <= i; j++) {
            if (divsA[i] % divsA[j] == 0) {
                subDivsA[i].push_back(j);
            }
        }
    }

    // Precompute multiples for every element in group B
    vector<vector<int>> supMultsB(szB);
    for (int i = 0; i < szB; i++) {
        for (int j = i; j < szB; j++) {
            if (divsB[j] % divsB[i] == 0) {
                supMultsB[i].push_back(j);
            }
        }
    }

    long long mA = divsA.back();
    long long mB = divsB.back();

    // dp_table[idxA][idxB] = sum of dp[u] where u_A == divsA[idxA] and u_B | divsB[idxB]
    vector<vector<int>> dp_table(szA, vector<int>(szB, 0));

    // GCD helper compatible with C++17
    auto gcd_ll = [](long long x, long long y) {
        while (y) {
            x %= y;
            swap(x, y);
        }
        return x;
    };

    for (int i = 1; i <= n; i++) {
        long long valA = gcd_ll(a[i], mA);
        long long valB = gcd_ll(a[i], mB);
        int idxA = mapA[valA];
        int idxB = mapB[valB];

        long long ways = (i == 1) ? 1 : 0;

        // Query: sum over all divisors of valA in group A
        for (int uA : subDivsA[idxA]) {
            ways += dp_table[uA][idxB];
            if (ways >= MOD) ways -= MOD;
        }

        cout << ways << "\n";

        // Update: push ways to all multiples of valB in group B
        int w_mod = (int)(ways % MOD);
        if (w_mod > 0) {
            for (int wB : supMultsB[idxB]) {
                dp_table[idxA][wB] += w_mod;
                if (dp_table[idxA][wB] >= MOD) dp_table[idxA][wB] -= MOD;
            }
        }
    }

    return 0;
}
