class Solution {
public:
    vector<int> successfulPairs(vector<int>& spells, vector<int>& potions, long long success) {
        int m = potions.size();
        sort(potions.begin(), potions.end());
        vector<int> res;
        for (int spell : spells) {
            long long need = (success + spell - 1) / spell; // ceil division
            int idx = lower_bound(potions.begin(), potions.end(), need) - potions.begin();
            res.push_back(m - idx);
        }
        return res;
    }
};

/*
-------------------------------------------------------
Problem 2300. Successful Pairs of Spells and Potions

Approach : Sorting + Binary Search
Pattern  : Binary Search, Lower Bound

Time      : O(n log n + m log n)
Aux Space : O(1)
Output    : O(m)

Key Insight:
For a spell x, we need:

    x * potion >= success

So the minimum potion required is:

    ceil(success / x)
    = (success + x - 1) / x

After sorting potions, use lower_bound() to find the
first potion >= required value.

All potions from that index to the end form successful
pairs.

-------------------------------------------------------
*/