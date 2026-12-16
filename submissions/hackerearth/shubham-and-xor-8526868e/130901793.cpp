#include <iostream>
#include <unordered_map>

using namespace std;
using ll = long long;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	unordered_map<int, ll> cnt;
	cnt.reserve(n);
	cnt.max_load_factor(0.7);

	ll ans = 0;

	for (int i=0; i<n; i++) {
		int x;
		cin >> x;

		ans += cnt[x];
		cnt[x]++;
	}

	cout << ans;
	return 0;
}