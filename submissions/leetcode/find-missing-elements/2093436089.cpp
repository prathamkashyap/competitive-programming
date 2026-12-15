class Solution {
public:
    vector<int> findMissingElements(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int start = nums[0];
        int end = nums[nums.size()-1];

        vector<int> missing;

        for (int i=start; i<end; i++) {
            bool found = false;
            for (int j=0; j<nums.size(); j++) {
                if (i == nums[j])
                    found = true;
            }
            if (!found) {
                missing.push_back(i);
            }
        }
        return missing;
    }
};