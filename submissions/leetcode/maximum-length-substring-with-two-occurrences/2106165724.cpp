class Solution {
public:
    int maximumLengthSubstring(string s) {
        vector<int> freq(26,0);

        int left = 0;
        int ans = 0;

        for (int right = 0; right < s.size(); right++) {
            freq[s[right] - 'a']++;

            while (freq[s[right] - 'a'] > 2) {
                freq[s[left] - 'a']--;
                left++;
            }

            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 3090. Maximum Length Substring With Two Occurrences

Approach : Sliding Window + Frequency Array
Pattern  : Two Pointers, Frequency Counting

Time      : O(n)
Aux Space : O(1)

Key Insight:
Maintain a window where every character appears at most
twice. When a character appears for the third time, move
the left pointer until its frequency becomes valid again.
The window is therefore always valid, so its length can
be used to update the answer.

-------------------------------------------------------
*/