#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Solution 1: Using a vector and reverse iteration
void reverseArray1() {
    int n;
    cin >> n;
    
    // Create vector to store integers
    vector<int> arr(n);
    
    // Read input array
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    // Print in reverse order
    for (int i = n - 1; i >= 0; i--) {
        cout << arr[i] << " ";
    }
}

// Solution 2: Using two-pointer technique
void reverseArray2() {
    int n;
    cin >> n;
    
    // Create dynamic array
    int* arr = new int[n];
    
    // Read input
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    // Reverse using two-pointer method
    for (int i = 0; i < n/2; i++) {
        // Swap elements from start and end
        int temp = arr[i];
        arr[i] = arr[n - 1 - i];
        arr[n - 1 - i] = temp;
    }
    
    // Print reversed array
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    
    // Free dynamically allocated memory
    delete[] arr;
}

// Solution 3: Using standard library reverse
void reverseArray3() {
    int n;
    cin >> n;
    
    // Create vector
    vector<int> arr(n);
    
    // Read input
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    // Use standard library reverse
    reverse(arr.begin(), arr.end());
    
    // Print reversed array
    for (int num : arr) {
        cout << num << " ";
    }
}

int main() {
    // Choose one of the methods to run
    reverseArray1();
    // reverseArray2();
    // reverseArray3();
    
    return 0;
}
