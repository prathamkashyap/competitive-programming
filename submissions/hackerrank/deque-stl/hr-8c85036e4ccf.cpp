#include <iostream>
#include <deque>
using namespace std;

void printKMax(int arr[], int n, int k) {
    deque<int> dq;
    
    // Process first k elements
    for (int i = 0; i < k; i++) {
        // Remove smaller elements from back
        while (!dq.empty() && arr[i] >= arr[dq.back()]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }
    
    // Process remaining elements
    for (int i = k; i < n; i++) {
        // Print max of previous window
        cout << arr[dq.front()] << " ";
        
        // Remove elements outside current window
        while (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }
        
        // Remove smaller elements from back
        while (!dq.empty() && arr[i] >= arr[dq.back()]) {
            dq.pop_back();
        }
        
        dq.push_back(i);
    }
    
    // Print max of last window
    cout << arr[dq.front()] << endl;
}

int main() {
    int t;
    cin >> t;
    
    while (t--) {
        int n, k;
        cin >> n >> k;
        
        int arr[n];
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        
        printKMax(arr, n, k);
    }
    
    return 0;
}
