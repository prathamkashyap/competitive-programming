#include <iostream>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;
	cin >> T;

	while (T--) {
		string s;
		cin >> s;

		int freq[26] = {0};
		for (char c : s) {
			freq[c - 'a']++;
		}

		int ans = 0;
		for (int i=0; i<26; i++) {
			ans += freq[i] / 2;
		}

		cout << ans << '\n';
	}
	return 0;
}