class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
        int left = 0;
        int zeroes = 0;
        int ans = 0;

        for (int right = 0; right < nums.size(); right++) {
            if (nums[right] == 0) {
                zeroes++;
            }

            while (zeroes > k) {
                if (nums[left] == 0)
                    zeroes--;

                left++;
            }

            ans = max(ans, right - left + 1);
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 1004. Max Consecutive Ones III

Approach : Sliding Window
Pattern  : Variable-Size Window

Time      : O(n)
Aux Space : O(1)

Key Insight:
Maintain a window containing at most `k` zeroes.

If the window contains more than `k` zeroes, move the
left pointer until the number of zeroes becomes valid.

The length of the largest valid window is the answer.

-------------------------------------------------------
*/