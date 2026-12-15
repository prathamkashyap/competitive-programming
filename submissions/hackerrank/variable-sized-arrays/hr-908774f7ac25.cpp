#include <iostream>
#include <vector>
using namespace std;

int main() {
    // n = number of arrays, q = number of queries
    int n, q;
    cin >> n >> q;
    
    // Create a vector of vectors to store variable-sized arrays
    vector<vector<int>> arrays(n);
    
    // Input arrays
    for (int i = 0; i < n; i++) {
        // k = size of current array
        int k;
        cin >> k;
        
        // Resize the current vector and input its elements
        arrays[i].resize(k);
        for (int j = 0; j < k; j++) {
            cin >> arrays[i][j];
        }
    }
    
    // Process queries
    for (int i = 0; i < q; i++) {
        // x = array index, y = element index
        int x, y;
        cin >> x >> y;
        
        // Print the value at specified index
        cout << arrays[x][y] << endl;
    }
    
    return 0;
}
