class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int maxProduct = 1;
        int n = nums.size();

        for (int i=0; i<n; i++) {
            maxProduct *= nums[i];
        }

        vector<int> productArray(n);
        for (int i=0; i<n; i++) {
            if (nums[i] != 0)
                productArray[i] = maxProduct/nums[i];

            else {
                int val=1;
                for (int j=0; j<n; j++) {
                    if (i != j)
                        val *= nums[j];
                }
                productArray[i] =  val;
            }
        }


        return productArray;

    }
};