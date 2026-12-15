#include <vector>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        // Values in nums and operations are bounded by 10^6
        vector<int> pos(1000001, -1);
        
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            
            int idx = pos[oldVal];
            nums[idx] = newVal;
            pos[newVal] = idx;
        }

        return nums;
    }
};
