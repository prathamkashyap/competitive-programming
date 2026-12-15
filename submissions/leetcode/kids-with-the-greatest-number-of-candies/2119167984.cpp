class Solution {
public:
    vector<bool> kidsWithCandies(vector<int>& candies, int extraCandies) {
        int maximum = *max_element(candies.begin(), candies.end());

        vector<bool> result;

        for (int candy : candies) {
            result.push_back(candy + extraCandies >= maximum);
        }

        return result;
    }
};

/*
-------------------------------------------------------
Problem 1431. Kids With the Greatest Number of Candies

Approach : Array Traversal
Pattern  : Maximum + Comparison

Time      : O(n)
Aux Space : O(1)

Key Insight:
First find the maximum number of candies among all kids.

For each kid, check:

    candies[i] + extraCandies >= maximum

If true, that kid can have the greatest number of
candies after receiving the extra candies.

-------------------------------------------------------
*/