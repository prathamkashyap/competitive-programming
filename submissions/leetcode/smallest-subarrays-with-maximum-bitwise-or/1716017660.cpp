class Solution {
public:
    // vector<int> smallestSubarrays(vector<int>& nums) {
    //     int n = nums.size();
    //     int curr = nums[0];

    //     for (int i=0; i<n; i++) {
    //         int maxXOR = 0;
    //         for (int j=i; j<n-1; j++) {
    //             curr = curr^nums[j+1];
    //             maxXOR = max(maxXOR, curr);
    //         }
    //         nums[i] = maxXOR;
    //     }
    //     return nums;
    // }

    vector<int> smallestSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> pos(31, -1);
        vector<int> ans(n);
        for (int i = n - 1; i >= 0; --i) {
            int j = i;
            for (int bit = 0; bit < 31; ++bit) {
                if (!(nums[i] & (1 << bit))) {
                    if (pos[bit] != -1) {
                        j = max(j, pos[bit]);
                    }
                } else {
                    pos[bit] = i;
                }
            }
            ans[i] = j - i + 1;
        }
        return ans;
    }
};