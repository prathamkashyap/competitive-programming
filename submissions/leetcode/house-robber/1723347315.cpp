class Solution {
public:
    int rob(vector<int>& nums) {

        // Simple logic of odd and even, NO DP --> FAILS
        // int rob_odd_houses = 0;
        // for (int i=0; i<nums.size(); i+=2) {
        //     rob_odd_houses += nums[i];
        // }
        // int rob_even_houses = 0;
        // for (int j=1; j<nums.size(); j+=2) {
        //     rob_even_houses += nums[j];
        // }

        // return max(rob_odd_houses, rob_even_houses);

        int rob1=0, rob2 = 0;
        int size = nums.size();
        int temp;
        for (int i=0; i<size; i++) {
            temp = max(nums[i]+rob1, rob2);
            rob1 = rob2;
            rob2 = temp;
        }
        return rob2;

    }
};