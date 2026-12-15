#include <iostream>

using namespace std;

long long f(long long n) {
    long long sum = 0;

    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }

    return sum * sum * sum;
}

void solve() {
    long long n, k;
    cin >> n >> k;

    if (k == 0) {
        cout << n << '\n';
        return;
    }

    long long slow = f(n);
    long long fast = f(f(n));

    while (slow != fast) {
        slow = f(slow);
        fast = f(f(fast));
    }

    long long cycleLength = 1;
    fast = f(slow);

    while (slow != fast) {
        fast = f(fast);
        cycleLength++;
    }

    long long cycleStart = 0;
    slow = n;
    fast = n;

    for (long long i = 0; i < cycleLength; i++)
        fast = f(fast);

    while (slow != fast) {
        slow = f(slow);
        fast = f(fast);
        cycleStart++;
    }

    long long steps;

    if (k <= cycleStart) {
        steps = k;
    } else {
        steps = cycleStart + (k - cycleStart) % cycleLength;
    }

    while (steps--)
        n = f(n);

    cout << n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}