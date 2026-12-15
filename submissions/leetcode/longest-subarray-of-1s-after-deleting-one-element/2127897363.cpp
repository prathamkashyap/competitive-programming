class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int left = 0;
        int zeros = 0;
        int ans = 0;

        for (int right = 0; right < nums.size(); right++) {
            if (nums[right] == 0)
                zeros++;
            
            while (zeros > 1) {
                if (nums[left] == 0)
                    zeros--;
                left++;
            }

            ans = max(ans, right - left);
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 1493. Longest Subarray of 1's After Deleting One Element

Approach : Sliding Window
Pattern  : Array / Two Pointers / Sliding Window

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain a window containing at most one zero. That zero
can be deleted, so the number of remaining 1's is the
window length minus one.

When the window contains more than one zero, move the
left pointer until it becomes valid again.

-------------------------------------------------------
*/