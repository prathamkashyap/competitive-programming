/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- The `right` pointer traverses the string exactly once.
- The `left` pointer also moves forward at most `n` times.
- Each character is inserted into and removed from the `HashSet` at most once.
- Therefore, the total time complexity is `O(n)`.

**Space Complexity:** `O(min(n, k))`
- The `HashSet` stores the characters in the current window.
- In the worst case, it stores all distinct characters in the string.
- Here, `k` is the size of the character set (e.g., 128 for ASCII, 256 for Extended ASCII, or larger for Unicode).

*/

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> char_set;
        int left = 0;
        int max_length = 0;
        
        for (int right = 0; right < s.length(); right++) {
            while (char_set.find(s[right]) != char_set.end()) {
                char_set.erase(s[left]);
                left++;
            }
            char_set.insert(s[right]);
            max_length = max(max_length, right - left + 1);
        }
        
        return max_length;
    }
};