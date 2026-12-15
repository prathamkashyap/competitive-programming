class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int maxProduct = *(nums.end()-1) * *(nums.end()-2) * *(nums.end()-3);
        maxProduct = max((*(nums.end()-1) * *(nums.begin()) * *(nums.begin()+1)), maxProduct);

        return maxProduct;
    }
};