class Solution {
public:
    int triangularSum(vector<int>& nums) {
        int n = nums.size();

        if (n == 1){
            return nums[0];
        }

        for (int j=0; j<n-1; j++){
            for (int i=0; i<n-j-1; i++){
                nums[i] = (nums[i] + nums[i+1]) % 10;
            }
        }
        return nums[0];
    }
};