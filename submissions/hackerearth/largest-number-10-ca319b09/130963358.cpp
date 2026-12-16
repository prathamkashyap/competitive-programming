#include <iostream>
#include <string>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	string n;
	int k;

	cin >> n >> k;

	string st;

	for (char c : n) {
		while (!st.empty() && k > 0 && st.back() < c) {
			st.pop_back();
			k--;
		}

		st.push_back(c);
	}

	while (k > 0) {
		st.pop_back();
		k--;
	}

	cout << st << '\n';
	return 0;
}