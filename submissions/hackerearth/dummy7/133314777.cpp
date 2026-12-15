#include <iostream>

using namespace std;

constexpr long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b, n;
    if (!(cin >> a >> b >> n)) return 0;

    long long diff = b - a;
    long long term = a + (n - 1) * diff;
    long long ans = ((term % MOD) + MOD) % MOD;

    cout << ans << '\n';
    return 0;
}
