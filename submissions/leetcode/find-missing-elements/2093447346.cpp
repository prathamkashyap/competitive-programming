/*

-------------------------------------------------------
Problem 3731. Find Missing Elements

Approach : Sorting + Linear Search
Pattern  : Sorting

Time      : O(n²)
Aux Space : O(1)
Output    : O(k)

Key Insight:
Sort the array first. Then, for every number between
the minimum and maximum values, perform a linear search
to check whether it exists in the array. If not, add it
to the answer.

-------------------------------------------------------

*/

// class Solution {
// public:
//     vector<int> findMissingElements(vector<int>& nums) {
//         sort(nums.begin(), nums.end());

//         int start = nums[0];
//         int end = nums[nums.size()-1];

//         vector<int> missing;

//         for (int i=start; i<end; i++) {
//             bool found = false;
//             for (int j=0; j<nums.size(); j++) {
//                 if (i == nums[j])
//                     found = true;
//             }
//             if (!found) {
//                 missing.push_back(i);
//             }
//         }
//         return missing;
//     }
// };


/*

-------------------------------------------------------
Problem 3731. Find Missing Elements

Approach : Hash Set
Pattern  : Hashing

Time      : O(n)
Aux Space : O(n)
Output    : O(k)

Key Insight:
Insert all given elements into a hash set. Then iterate
through the expected range [1...n]. Any value not found
in the set is a missing element and is added to the
answer.

-------------------------------------------------------

*/

class Solution {
public:
    vector<int> findMissingElements(vector<int>& nums) {
        unordered_set<int> seen(nums.begin(), nums.end());

        int start = *min_element(nums.begin(), nums.end());
        int end = *max_element(nums.begin(), nums.end());

        vector<int> missing;

        for (int i = start; i <= end; i++) {
            if (!seen.count(i))
                missing.push_back(i);
        }

        return missing;
    }
};