/*
-------------------------------------------------------
Problem 2215. Find the Difference of Two Arrays

Approach : Hash Set
Pattern  : Array / Hash Table / Set Difference

Time      : O(n + m)
Aux Space : O(n + m)
Output    : O(n + m)

Key Insight:
Store both arrays in separate sets to remove duplicates.
Then, for every value in set1, add it to the first
answer if it is absent from set2.

Similarly, values present only in set2 go into the
second answer.

-------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> findDifference(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> set1(nums1.begin(), nums1.end());
        unordered_set<int> set2(nums2.begin(), nums2.end());

        vector<vector<int>> ans(2);

        for (int num : set1) {
            if (!set2.count(num))
                ans[0].push_back(num);
        }

        for (int num : set2) {
            if (!set1.count(num))
                ans[1].push_back(num);
        }

        return ans;
    }
};