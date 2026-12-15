#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;
	cin >> T;

	while (T--) {
		int n;
		string s, t;

		cin >> n;
		cin >> s >> t;

		vector<int> cntS(26, 0);
		vector<int> cntT(26, 0);

		int wildcards = 0;

		for (char c : s) {
			if (c == '?') {
				wildcards++;
			} else {
				cntS[c - 'a']++;
			}
		}

		for (char c : t) {
			cntT[c - 'a']++;
		}

		bool possible = true;
		int needed = 0;

		for (int i=0; i<26; i++) {
			if (cntS[i] > cntT[i]) {
				possible = false;
				break;
			}

			needed += cntT[i] - cntS[i];
		}

		if (possible && needed <= wildcards)
			cout << "Yes\n";
		else
			cout << "No\n";
	}
	return 0;
}