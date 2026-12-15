#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void mergeSort(vector<ll>& a, vector<ll>& temp, int l, int r) {
    if (l >= r) return;

    int mid = l + (r - l) / 2;

    mergeSort(a, temp, l, mid);
    mergeSort(a, temp, mid + 1, r);

    int i = l, j = mid + 1, k = l;

    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = a[i++];
    }

    while (j <= r) {
        temp[k++] = a[j++];
    }

    for (int p = l; p <= r; p++) {
        a[p] = temp[p];
    }
}

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n), temp(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    mergeSort(a, temp, 0, n - 1);

    ll ans = LLONG_MIN;
    ll prefixSum = 0;

    for (int i = 0; i < n; i++) {
        ll k = a[i];
        ll currentSum = 1LL * (n - i) * k - prefixSum;

        ans = max(ans, currentSum);
        prefixSum += a[i];
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}