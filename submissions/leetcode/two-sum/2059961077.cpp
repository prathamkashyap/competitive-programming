// Brute force Solution
// class Solution {
// public:
//     vector<int> twoSum(vector<int>& nums, int target) {
//         vector<int> result;
//         for(int i=0; i<nums.size()-1; i++) {
//             for (int j=i+1; j<nums.size(); j++){
//                 if (nums[i]+nums[j] == target) {
//                     result.push_back(i);
//                     result.push_back(j);
//                     return result;
//                 }
//             }
//         }
//         return result;
//     }
// };


// // Optimal Solution
// class Solution{
// public:
//   vector<int> twoSum(vector<int>& nums, int target) {
//     unordered_map<int, int> numIndex;
//     for (int i=0; i < nums.size(); i++) {
//       int complement = target - nums[i];
//       if (numIndex.find(complement) != numIndex.end()) {
//         return {numIndex[complement], i};
//       }
//       numIndex[nums[i]] = i;
//     }
//     return {};
//   }
// };

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        int n = nums.size();

        for (int i=0; i<n-1; i++) {
            for (int j=i+1; j<n; j++) {
                if (nums[i] + nums[j] == target) {
                    return {i, j};
                }
            }
        }
        return nums;
    }
};