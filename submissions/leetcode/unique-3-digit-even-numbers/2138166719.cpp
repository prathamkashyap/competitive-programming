/*
-------------------------------------------------------
Problem 3483. Unique 3-Digit Even Numbers

Approach : Enumeration + Hash Set
Pattern  : Array, Hashing, Brute Force

Time      : O(n^3)
Aux Space : O(n^3)
Output    : O(1)

Key Insight:
The hundreds digit cannot be zero.
The units digit must be even.
Each array index can be used only once.

Store every valid number in a set so repeated digits
do not produce duplicate numbers.

-------------------------------------------------------
*/

#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
    int totalNumbers(vector<int>& digits) {
        unordered_set<int> numbers;
        int n = digits.size();

        for (int i = 0; i < n; i++) {
            if (digits[i] % 2 != 0) {
                continue;
            }

            for (int j = 0; j < n; j++) {
                if (i == j) {
                    continue;
                }

                for (int k = 0; k < n; k++) {
                    if (k == i || k == j || digits[k] == 0) {
                        continue;
                    }

                    int number = digits[k] * 100
                               + digits[j] * 10
                               + digits[i];

                    numbers.insert(number);
                }
            }
        }

        return numbers.size();
    }
};