class Solution {
public:
    bool isVowel(char c) {
        return c == 'a' || c == 'e' || c == 'i' ||
        c == 'o' || c == 'u';
    }

    int maxVowels(string s, int k) {
        int count = 0;

        for (int i=0; i<k; i++) {
            if (isVowel(s[i]))
                count++;
        }

        int ans = count;

        for (int i=k; i<s.size(); i++) {
            if (isVowel(s[i]))
                count++;
            
            if (isVowel(s[i-k]))
                count--;

            ans = max(ans, count);
        }
        
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 1456. Maximum Number of Vowels in a Substring
              of Given Length

Approach : Sliding Window
Pattern  : Fixed-Size Window

Time      : O(n)
Aux Space : O(1)

Key Insight:
Maintain the number of vowels in the current window of
size `k`.

When the window moves:
- Add the new character entering the window.
- Remove the character leaving the window.
- Update the maximum vowel count.

-------------------------------------------------------
*/