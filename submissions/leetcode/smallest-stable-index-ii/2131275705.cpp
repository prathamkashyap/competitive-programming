/*
-------------------------------------------------------
Problem 3904. Smallest Stable Index II

Approach : Prefix Maximum + Suffix Minimum
Pattern  : Array / Prefix-Suffix

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Precompute the minimum value of every suffix.
During the left-to-right traversal, maintain the maximum
value of the current prefix.

For every index i:

    instability = prefixMax - suffixMin[i]

Return the first index where instability <= k.

-------------------------------------------------------
*/

class Solution {
public:
    int firstStableIndex(vector<int>& nums, int k) {
        int n = nums.size();

        vector<int> velqanidor = nums;

        vector<int> suffixMin(n);
        suffixMin[n - 1] = velqanidor[n - 1];

        for (int i = n - 2; i >= 0; i--)
            suffixMin[i] = min(suffixMin[i + 1], velqanidor[i]);

        int prefixMax = 0;

        for (int i = 0; i < n; i++) {
            prefixMax = max(prefixMax, velqanidor[i]);

            if (prefixMax - suffixMin[i] <= k)
                return i;
        }

        return -1;
    }
};