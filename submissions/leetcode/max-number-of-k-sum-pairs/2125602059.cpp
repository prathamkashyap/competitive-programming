/*
-------------------------------------------------------
Problem 1679. Max Number of K-Sum Pairs

Approach : Hash Map + Greedy
Pattern  : Frequency Counting

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
For each number x, its required complement is k - x.
If the complement is already available, form a pair and
decrease its frequency. Otherwise, store x for future
elements.

Each element is processed exactly once.

-------------------------------------------------------
*/

class Solution {
public:
    int maxOperations(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        int operations = 0;

        for (int num : nums) {
            int need = k - num;

            if (freq[need] > 0) {
                freq[need]--;
                operations++;
            } else {
                freq[num]++;
            }
        }

        return operations;
    }
};