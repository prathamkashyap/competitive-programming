class Solution {
public:
    bool closeStrings(string word1, string word2) {
        if (word1.size() != word2.size())
            return false;

        vector<int> freq1(26, 0);
        vector<int> freq2(26, 0);

        for (char c : word1)
            freq1[c - 'a']++;

        for (char c : word2)
            freq2[c - 'a']++;

        for (int i = 0; i < 26; i++) {
            if ((freq1[i] == 0) != (freq2[i] == 0))
                return false;
        }

        sort(freq1.begin(), freq1.end());
        sort(freq2.begin(), freq2.end());

        return freq1 == freq2;
    }
};

/*
-------------------------------------------------------
Problem 1657. Determine if Two Strings Are Close

Approach : Frequency Counting + Sorting
Pattern  : String / Hash Table / Sorting

Time      : O(n + m + 26 log 26)
Aux Space : O(26)
Output    : O(1)

Key Insight:
Operation 1 allows arbitrary rearrangement of characters.
Operation 2 allows frequencies to be exchanged between
existing characters.

Thus, both strings must contain the same characters, and
their character frequencies must form the same multiset.

-------------------------------------------------------
*/