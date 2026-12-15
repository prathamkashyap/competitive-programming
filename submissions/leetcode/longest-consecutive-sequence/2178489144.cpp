/*
-------------------------------------------------------
Problem 128. Longest Consecutive Sequence

Approach : Hash Set
Pattern  : Arrays, Sequence Expansion

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
Start a sequence only if x - 1 is absent.
Extend it while consecutive elements exist.

-------------------------------------------------------
*/

#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> st(nums.begin(), nums.end());
        int longest = 0;

        for (int x : st) {
            // Start only at the beginning of a sequence.
            if (st.find(x - 1) != st.end()) {
                continue;
            }

            int current = x;
            int length = 1;

            while (st.find(current + 1) != st.end()) {
                current++;
                length++;
            }

            longest = max(longest, length);
        }

        return longest;
    }
};