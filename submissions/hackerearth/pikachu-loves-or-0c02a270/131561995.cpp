#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
	int n;
	ll k;
	cin >> n >> k;

	vector<ll> a(n);
	for (ll &x : a)
		cin >> x;

	vector<vector<int>> pref(30, vector<int>(n+1, 0));

	for (int b=0; b<30; ++b) {
		for (int i=0; i<n; ++i)
			pref[b][i+1] = pref[b][i] + ((a[i] >> b) & 1);
	}

	for (int i=0; i<n; ++i) {
		int l = max(0LL, i-k);
		ll ans = 0;

		for (int b=0; b<30; ++b) {
			if (pref[b][i+1] - pref[b][l] > 0)
				ans |= (1LL << b);
		}

		cout << ans << (i+1 == n ? '\n' : ' ');
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}