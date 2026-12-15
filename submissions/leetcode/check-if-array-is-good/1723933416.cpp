class Solution {
public:
    bool isGood(vector<int>& nums) {
        int size = nums.size();
        bool isGood = true;
        sort(nums.begin(), nums.end());
        
        for (int i=1; i<size; i++) {
            if (nums[i-1] == i) isGood = true;
            else return false;
        }
        
        if (nums[size-1] == size-1) return true;
        return false;
    }
};