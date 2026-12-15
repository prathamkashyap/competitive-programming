/*
-------------------------------------------------------
Problem 2390. Removing Stars From a String

Approach : Stack Simulation
Pattern  : String / Stack

Time      : O(n)
Aux Space : O(1)
Output    : O(n)

Key Insight:
Store every non-star character. When a star appears,
remove the most recently stored character.

The problem guarantees that every star has a character
available to remove.

-------------------------------------------------------
*/

class Solution {
public:
    string removeStars(string s) {
        string ans;

        for (char c : s) {
            if (c == '*')
                ans.pop_back();
            else
                ans.push_back(c);
        }

        return ans;
    }
};