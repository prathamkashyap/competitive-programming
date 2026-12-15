#include <bits/stdc++.h>
using namespace std;

int main() {
	// your code goes here
	int n;
	cin >> n;
	
	vector<int> heights(n);
	for (int i=0; i<n; i++) {
	    cin >> heights[i];
	}
	
	int left = 0;
	int right = n - 1;
	int maxCapacity = 0;
	
	while (left < right) {
	    int width = right - left;
	    int height = min(heights[left], heights[right]);
	    
	    maxCapacity = max(maxCapacity, width * height);
	    
	    if (heights[left] < heights[right]) {
	        left++;
	    } else {
	        right--;
	    }
	}
	
	cout << maxCapacity;
    return 0;
}
