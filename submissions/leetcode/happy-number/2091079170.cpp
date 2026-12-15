/*

-------------------------------------------------------
Problem 202. Happy Number

Approach : Hash Set + Simulation
Pattern  : Hashing, Math

Time      : O(log n)
Aux Space : O(log n)
Output    : O(1)

Key Insight:
Repeatedly replace the number with the sum of the
squares of its digits. If the sequence reaches 1, the
number is happy. Otherwise, it eventually enters a
cycle. A hash set is used to detect previously seen
values and identify the cycle.

-------------------------------------------------------

*/

class Solution {
public:
    bool isHappy(int n) {
        unordered_set<int> seen;

        auto getNext = [](int num) {
            int total = 0;
            while (num > 0) {
                int digit = num % 10;
                total += digit * digit;
                num /= 10;
            }
            return total;
        };

        while (n != 1 && !seen.count(n)) {
            seen.insert(n);
            n = getNext(n);
        }

        return n == 1;
    }
};
