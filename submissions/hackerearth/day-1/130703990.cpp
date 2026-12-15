#include <iostream>
using namespace std;

using ll = long long;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t--) {
		int n;
		cin >> n;

		ll cur = 0;

		for (int i=0; i<=n; i++) {
			ll x;
			cin >> x;

			cur += x;

			if (i != n && cur % 2 == 0)
				cur++;
		}
		cout << cur << "\n";
	}

	return 0;
}