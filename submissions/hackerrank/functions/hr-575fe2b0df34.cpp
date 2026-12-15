#include <iostream>
#include <algorithm>
using namespace std;

// Method 1: Using simple if-else comparisons
int max_of_four(int a, int b, int c, int d) {
    int max_num = a;
    if (b > max_num) max_num = b;
    if (c > max_num) max_num = c;
    if (d > max_num) max_num = d;
    return max_num;
}

// Method 2: Using std::max() function
int max_of_four_alt1(int a, int b, int c, int d) {
    return max({a, b, c, d});
}

// Method 3: Using ternary operators
int max_of_four_alt2(int a, int b, int c, int d) {
    int max1 = (a > b) ? a : b;
    int max2 = (c > d) ? c : d;
    return (max1 > max2) ? max1 : max2;
}

int main() {
    int a, b, c, d;
    
    // Input four integers
    cin >> a >> b >> c >> d;
    
    // Call and print the result
    cout << max_of_four(a, b, c, d) << endl;
    
    return 0;
}
