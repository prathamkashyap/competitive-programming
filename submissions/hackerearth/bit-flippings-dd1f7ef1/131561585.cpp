#include <iostream>
#include <vector>
#include <string>

using namespace std;
using ll = long long;

int main() {
	ios::sync_with_stdio;
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<string> a(n);
	int mx = 0;

	for (string &s : a) {
		cin >> s;
		mx = max(mx, (int)s.size());
	}

	vector<bool> seen(mx, false);
	int cnt = 0;

	for (const string &s : a) {
		for (int i=0; i<(int)s.size(); ++i) {
			if (s[i] == '1' && !seen[i]) {
				seen[i] = true;
				++cnt;
			}
		}
	}

	cout << (cnt % 2 ? 'A' : 'B') << '\n';
	cout << cnt << '\n';

	return 0;
}