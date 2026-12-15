/*

-------------------------------------------------------
Problem 1. Two Sum

Approach : Hash Map
Pattern  : Hashing

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Traverse the array once while storing each element and
its index in a hash map. For every number, compute its
complement (target − current value). If the complement
has already been seen, return the stored index and the
current index immediately.

-------------------------------------------------------

*/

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

// First Code
// class Solution {
// public:
//     vector<int> twoSum(vector<int>& nums, int target) {
//         int n = nums.size();

//         for (int i = 0; i < n - 1; i++) {
//             for (int j = i + 1; j < n; j++) {
//                 if (nums[i] + nums[j] == target) {
//                     return {i, j};
//                 }
//             }
//         }
//         return nums;
//     }
// };

// // Second Code --> O(nlogn)
// class Solution {
// public:
//     vector<int> twoSum(vector<int>& nums, int target) {

//         vector<pair<int,int>> v;

//         // Store value and original index
//         for(int i = 0; i < nums.size(); i++)
//         {
//             v.push_back({nums[i], i});
//         }

//         // Sort according to values
//         sort(v.begin(), v.end());

//         int i = 0;
//         int j = v.size() - 1;

//         while(i < j)
//         {
//             int sum = v[i].first + v[j].first;

//             if(sum == target)
//             {
//                 return {v[i].second, v[j].second};
//             }
//             else if(sum < target)
//             {
//                 i++;
//             }
//             else
//             {
//                 j--;
//             }
//         }

//         return {-1};
//     }
// };

// Third Code
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
      unordered_map<int, int> mp;

      for (int i=0; i<nums.size(); i++) {
        int otherHalf = target - nums[i];
        
        if (mp.find(otherHalf) != mp.end()) {
            return {mp[otherHalf], i};
        }

        mp[nums[i]] = i;
      }  
      return {};
    }
};