#include <iostream>
#include <string>

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t--) {
		int n;
		string s;

		cin >> n >> s;

		int ans = 0;

		for (char c : s) {
			if (c == '1')
				++ans;
		}

		cout << ans << '\n';
	}

	return 0;
}