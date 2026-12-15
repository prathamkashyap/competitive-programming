class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;

        for (int bit = 0; bit < 32; bit++) {
            int count = 0;

            for (int num : nums) {
                if ((num >> bit) & 1)
                    count++;
            }

            if (count % 3 != 0)
                ans |= (1 << bit);
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 137. Single Number II

Approach : Bit Manipulation + Bit Counting
Pattern  : Bit Manipulation

Time      : O(32n) = O(n)
Aux Space : O(1)

Key Insight:
For every bit position, count the number of set bits.
Since all numbers except one occur three times, their
contribution is divisible by 3. The remaining bits belong
to the unique number.
-------------------------------------------------------
*/