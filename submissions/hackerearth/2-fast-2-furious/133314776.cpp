#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    long long max_dom = 0;
    long long max_brian = 0;

    for (int i = 0; i + 1 < n; ++i) {
        max_dom = max(max_dom, llabs(a[i + 1] - a[i]));
        max_brian = max(max_brian, llabs(b[i + 1] - b[i]));
    }

    if (max_dom > max_brian) {
        cout << "Dom\n";
    } else if (max_brian > max_dom) {
        cout << "Brian\n";
    } else {
        cout << "Tie\n";
    }

    cout << max(max_dom, max_brian) << '\n';
    return 0;
}
