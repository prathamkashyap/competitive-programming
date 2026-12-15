class Solution {
public:
    vector<int> buildArray(vector<int>& nums) {
        int size = nums.size();
        vector<int> copy (size);
        for (int i=0; i<size; i++) {
            copy.at(i) = nums.at(nums.at(i));
        }
        return copy;
    }
};