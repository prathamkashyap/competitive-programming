class Solution {
public:
    int maxSubarrayLength(vector<int>& nums, int k) {
        unordered_map<int, int> freq;

        int left = 0;
        int ans = 0;

        for (int right = 0; right < nums.size(); right++) {
            freq[nums[right]]++;

            while (freq[nums[right]] > k) {
                freq[nums[left]]--;
                left++;
            }

            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 2958. Length of Longest Subarray With at Most
K Frequency

Approach : Sliding Window + Hash Map
Pattern  : Two Pointers, Frequency Counting

Time      : O(n)
Aux Space : O(n)

Key Insight:
Maintain a valid window in which every number appears
at most k times. When nums[right] makes its frequency
greater than k, move left forward until the window becomes
valid again. At every valid position, update the maximum
window length.

-------------------------------------------------------
*/