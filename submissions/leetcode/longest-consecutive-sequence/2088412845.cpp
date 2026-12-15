/*

-------------------------------------------------------
Problem 128. Longest Consecutive Sequence

Approach : Hash Set
Pattern  : Hashing

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Store all numbers in a hash set for O(1) lookups.
Only begin expanding a sequence from numbers that do
not have a predecessor (num - 1). This ensures every
consecutive sequence is traversed exactly once.

-------------------------------------------------------

*/

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> st(nums.begin(), nums.end());

        int longest = 0;

        for (int num : st) {
            // Start only if it is the beginning of a sequence
            if (!st.count(num - 1)) {
                int current = num;
                int length = 1;

                while (st.count(current + 1)) {
                    current++;
                    length++;
                }

                longest = max(longest, length);
            }
        }

        return longest;
    }
};
