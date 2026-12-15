#include <iostream>
using namespace std;

int main() {
    // Input the range
    int a, b;
    cin >> a >> b;
    
    // For loop to iterate through the range
    for (int n = a; n <= b; n++) {
        // Check conditions for single-digit numbers (1-9)
        if (n >= 1 && n <= 9) {
            // Print word representation
            switch(n) {
                case 1: cout << "one" << endl; break;
                case 2: cout << "two" << endl; break;
                case 3: cout << "three" << endl; break;
                case 4: cout << "four" << endl; break;
                case 5: cout << "five" << endl; break;
                case 6: cout << "six" << endl; break;
                case 7: cout << "seven" << endl; break;
                case 8: cout << "eight" << endl; break;
                case 9: cout << "nine" << endl; break;
            }
        }
        // Check for even/odd numbers greater than 9
        else {
            // Check if number is even or odd
            if (n % 2 == 0) {
                cout << "even" << endl;
            } else {
                cout << "odd" << endl;
            }
        }
    }
    
    return 0;
}
