/*
-------------------------------------------------------
Problem 3863. Minimum Operations to Sort a String

Approach : Greedy + Case Analysis
Pattern  : Strings

Time      : O(n)
Aux Space : O(1)

Key Insight:
The answer depends on the positions of the minimum
and maximum characters.

Already sorted -> 0
Unsorted length 2 -> -1
Minimum at start or maximum at end -> 1
Minimum or maximum in the interior -> 2
Otherwise -> 3

-------------------------------------------------------
*/

#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minOperations(string s) {
        int n = s.size();

        if (is_sorted(s.begin(), s.end())) {
            return 0;
        }

        if (n == 2) {
            return -1;
        }

        char mn = *min_element(s.begin(), s.end());
        char mx = *max_element(s.begin(), s.end());

        if (s[0] == mn || s[n - 1] == mx) {
            return 1;
        }

        for (int i = 1; i < n - 1; i++) {
            if (s[i] == mn || s[i] == mx) {
                return 2;
            }
        }

        return 3;
    }
};