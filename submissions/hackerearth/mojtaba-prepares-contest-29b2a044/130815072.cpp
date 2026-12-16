#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t--) {
		int g, p;
		cin >> g >> p;

		int n;
		cin >> n;

		int c1 = 0, c2 = 0;
		
		while (n--) {
			int x, y;
			cin >> x >> y;

			c1 += x;
			c2 += y;
		}

		int ans1 = c1 * g + c2 * p;
		int ans2 = c1 * p + c2 * g;

		cout << min(ans1, ans2) << '\n';
	}

	return 0;
}