/*

-------------------------------------------------------
Problem 3016. Minimum Number of Pushes to Type Word I

Approach : Greedy
Pattern  : Greedy

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Assign the cheapest button positions first. The first
8 characters require 1 push each, the next 8 require
2 pushes each, and so on. Since every character in
Word I is distinct, only the word length matters.

-------------------------------------------------------

*/

class Solution {
public:
    int minimumPushes(string word) {
        int ans = 0;

        for (int i = 0; i < word.size(); i++) {
            ans += (i / 8) + 1;
        }

        return ans;
    }
};