/*

-------------------------------------------------------
Problem 1464. Maximum Product of Two Elements in an Array

Approach : Single Pass
Pattern  : Array

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
The answer depends only on the two largest elements.
Track the largest and second largest values in one
traversal, then compute:

    (largest - 1) * (secondLargest - 1)

-------------------------------------------------------

*/

class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int largest = INT_MIN;
        int secondLargest = INT_MAX;

        for (int i=0; i<nums.size(); i++) {
            if (nums[i] > largest) {
                secondLargest = largest;
                largest = nums[i];
            }

            else if (nums[i] > secondLargest){
                secondLargest = nums[i];
            }
        }

        return (largest - 1) * (secondLargest - 1);

    }
};