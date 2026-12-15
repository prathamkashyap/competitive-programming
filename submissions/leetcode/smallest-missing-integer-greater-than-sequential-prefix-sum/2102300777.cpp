class Solution {
public:
    int missingInteger(vector<int>& nums) {
        int sum = nums[0];

        for (int i=1; i<nums.size(); i++) {
            if (nums[i] == nums[i-1] + 1)
                sum += nums[i];
            else
                break;
        }

        unordered_set<int> st(nums.begin(), nums.end());

        while (st.count(sum))
            sum++;

        return sum;
    }
};


/*

-------------------------------------------------------
Problem 2996. Smallest Missing Integer Greater Than
Sequential Prefix Sum

Approach : Hash Set + Sequential Prefix Sum
Pattern  : Array, Hashing

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
First find the longest sequential prefix beginning at
nums[0] and calculate its sum. Then start from that sum
and increment until an integer is found that does not
exist in nums.

-------------------------------------------------------

*/