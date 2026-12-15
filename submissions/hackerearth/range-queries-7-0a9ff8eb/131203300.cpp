#include <iostream>
using namespace std;

long long countOn(long long n, int x) {
    if (n <= 0) return 0;

    long long half = 1LL << (x - 1);
    long long cycle = 1LL << x;

    long long full = (n + 1) / cycle;
    long long rem = (n + 1) % cycle;

    return full * half + max(0LL, rem - half);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long L, R;
        int x;

        cin >> L >> R >> x;

        cout << countOn(R, x) - countOn(L - 1, x) << '\n';
    }

    return 0;
}