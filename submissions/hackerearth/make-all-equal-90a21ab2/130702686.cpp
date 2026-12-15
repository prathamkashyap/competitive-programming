#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll solve(int n, vector<int> a, vector<int> b) {
	int mx = *min_element(a.begin(), a.end());

	for (int x = mx; x >= 0; x--) {
		bool ok = true;
		ll ans = 0;

		for (int i=0; i<n; i++) {
		    if (b[i] == 0) {
				if (a[i] != x) {
					ok = false;
					break;
				}
				continue;
			}
			if (a[i] < 0 || (a[i] - x) % b[i]) {
				ok = false;
				break;
			}

			ans += (a[i] - x) / b[i];
		}

		if (ok)	return ans;
	}
	return -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;
	
	vector<int> a(n), b(n);

	for (int &x : a) {
		cin >> x;
	}

	for (int &y : b) {
		cin >> y;
	}
	
	cout << solve(n, a, b);
	return 0;
}