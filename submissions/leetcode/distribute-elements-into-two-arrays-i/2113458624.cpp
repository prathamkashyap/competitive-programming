class Solution {
public:
    vector<int> resultArray(vector<int>& nums) {
        vector<int> arr1 = {nums[0]};
        vector<int> arr2 = {nums[1]};

        for (int i=2; i<nums.size(); i++) {
            if (arr1.back() > arr2.back()) {
                arr1.push_back(nums[i]);
            }
            else {
                arr2.push_back(nums[i]);
            }
        }

        arr1.insert(arr1.end(), arr2.begin(), arr2.end());
        return arr1;
    }
};

/*
-------------------------------------------------------
Problem 3069. Distribute Elements Into Two Arrays I

Approach : Simulation
Pattern  : Array Simulation

Time      : O(n)
Aux Space : O(n)

Key Insight:
Initialize arr1 with nums[0] and arr2 with nums[1].
For every remaining element, compare the last elements
of arr1 and arr2. Append to arr1 if its last element is
greater; otherwise append to arr2. Finally, concatenate
arr2 to arr1.

-------------------------------------------------------
*/