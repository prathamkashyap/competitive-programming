#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<ll> a(n), b(n), c(n);

	for (ll &x : a)
		cin >> x;

	for (ll &x : b)
		cin >> x;

	for (ll &x : c)
		cin >> x;

	ll ans = 0;

	for (int i=0; i<n; i++) {
		ll x = a[i] ^ b[i];
		ll d = 0;

		int p = -1;

		for (int j = 29; j >= 0; j--) {
			if ((c[i] & (1LL << j)) && !(x & (1LL << j))) {
				p = j;
				break;
			}
		}

		if (p != -1) {
			d = 1LL << p;

			for (int j = p - 1; j >= 0; j--) {
				if ((c[i] & (1LL << j)) && !(x & (1LL << j)))
					d |= 1LL << j;
			}
		} else {
			d = c[i] & -c[i];
		}

		ans += x ^ d;
	}

	cout << ans << '\n';

	return 0;
}