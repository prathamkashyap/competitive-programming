/*

-------------------------------------------------------
Problem 3016. Minimum Number of Pushes to Type Word II

Approach : Greedy + Sorting
Pattern  : Greedy, Hashing

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Count the frequency of each character and assign the
most frequent characters to the cheapest button
positions. The first 8 most frequent characters require
1 push, the next 8 require 2 pushes, and so on,
minimizing the total number of pushes.

-------------------------------------------------------

*/

class Solution {
public:
    int minimumPushes(string word) {
        vector<int> freq(26, 0);

        for (char c : word)
            freq[c - 'a']++;

        sort(freq.begin(), freq.end(), greater<int>());

        int pushes = 0;

        for (int i = 0; i < 26; i++) {
            if (freq[i] == 0)
                break;

            pushes += freq[i] * (i / 8 + 1);
        }

        return pushes;
    }
};