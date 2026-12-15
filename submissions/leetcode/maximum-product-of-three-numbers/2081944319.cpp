class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        // int maxProduct = *(nums.end()-1) * *(nums.end()-2) * *(nums.end()-3);
        // maxProduct = max((*(nums.end()-1) * *(nums.begin()) * *(nums.begin()+1)), maxProduct);

        // return maxProduct;

        int n = nums.size();
        // Product of the three largest numbers
        int option1 = nums[n-1] * nums[n-2] * nums[n-3];
        // Product of the two smallest numbers and the largest number
        int option2 = nums[n-1] * nums[0] * nums[1];
        
        return max(option1, option2);

    }
};