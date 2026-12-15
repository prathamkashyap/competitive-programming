/*
-------------------------------------------------------
Problem 3875. Construct Uniform Parity Array I

Approach : Parity Observation
Pattern  : Math / Parity

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
If all elements are even, keep them unchanged.

Otherwise, choose any odd element as a reference.
Keep every odd element unchanged, and for every even
element subtract that odd element:

    even - odd = odd

Thus, all elements can always be made to have the same
parity.

-------------------------------------------------------
*/

class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        return true;
    }
};