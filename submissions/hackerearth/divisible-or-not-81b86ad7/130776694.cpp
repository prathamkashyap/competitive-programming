#include <iostream>
#include <vector>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<int> listOfNumbers(n);

	for (int i=0; i<n; i++) {
		cin >> listOfNumbers[i];
	}

	if (listOfNumbers[n-1] % 10 == 0) {
		cout << "Yes" << endl;
	}
	else {
		cout << "No" << endl;
	}
	return 0;
}