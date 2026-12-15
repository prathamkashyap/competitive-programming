#include <iostream>
#include <vector>
using namespace std;

int solve() {

    int N;
    cin >> N;
    
    vector<int> arr(N);
    int maxSum = 0;
    
    for (int i=0; i<N; i++) {
        cin >> arr[i];
        maxSum += arr[i];
    }
    
    if (maxSum % 2 == 1) return -1;
    else return maxSum / 2;

}

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    cout << solve() << '\n';
	}

}
