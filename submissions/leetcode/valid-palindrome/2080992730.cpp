/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- The two pointers (`left` and `right`) traverse the string from both ends.
- Each character is visited at most once while skipping non-alphanumeric characters or comparing characters.
- Therefore, the total time complexity is `O(n)`.

**Space Complexity:** `O(1)`
- Only a constant amount of extra space is used for the two pointers.
- No additional data structures are allocated.

*/

#include <cctype>

class Solution {
public:
    bool isPalindrome(string s) {
        int left = 0, right = s.size() - 1;

        while (left < right) {
            while (left < right && !isalnum(s[left])) left++;
            while (left < right && !isalnum(s[right])) right--;

            if (tolower(s[left]) != tolower(s[right])) return false;
            left++;
            right--;
        }
        return true;
    }
};
