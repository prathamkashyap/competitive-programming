/*

## Complexity Analysis

Time Complexity: O(n)
- The right pointer traverses the string exactly once, from left to right.
- The left pointer moves forward at most n times throughout the algorithm.
- Each character is inserted into and removed from the unordered_set at most once.
- Hash set operations (find, insert, and erase) take O(1) time on average.
- Therefore, the overall time complexity is O(n) on average, where n is the length of the string.

Space Complexity: O(min(n, k))
- The unordered_set stores the distinct characters present in the current sliding window.
- At any point, the set contains at most min(n, k) characters.
- Here, n represents the length of the string, and k represents the size of the character set (alphabet).
- For a fixed-size character set, such as ASCII, the auxiliary space complexity is O(1).
- For a variable-sized character set, the auxiliary space complexity is O(min(n, k)).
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