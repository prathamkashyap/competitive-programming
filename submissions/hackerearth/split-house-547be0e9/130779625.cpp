#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	string s;
	cin >> s;

	for (int i = 0; i + 1 < n; i++) {
		if (s[i] == 'H' && s[i + 1] == 'H') {
			cout << "NO";
			return 0;
		}
	}

	for (char &c : s) {
		if (c == '.')
			c = 'B';
	}

	cout << "YES\n";
	cout << s;
	
	return 0;
}