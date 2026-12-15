/*

## Complexity Analysis

**Time Complexity:** `O(|s| + |t|)`
- One pass initializes the frequency array using the characters of `t`.
- The `right` pointer traverses the string `s` exactly once.
- The `left` pointer also moves forward at most `|s|` times while shrinking the window.
- Each character of `s` is processed at most twice (once by `right` and once by `left`), resulting in an overall time complexity of `O(|s| + |t|)`.

**Space Complexity:** `O(1)`
- A fixed-size frequency array of size `128` is used to store character counts.
- The size of the array does not depend on the input size, so the auxiliary space is constant.

*/

class Solution {
public:
    string minWindow(string s, string t) {
        if (s.size() < t.size()) {
            return "";
        }

        int need[128] = {0};

        for (char c : t) {
            need[c]++;
        }

        int left = 0;
        int required = t.size();
        int minLen = INT_MAX;
        int start = 0;

        for (int right = 0; right < (int)s.size(); right++) {
            if (need[s[right]] > 0) {
                required--;
            }

            need[s[right]]--;

            while (required == 0) {
                if (right - left + 1 < minLen) {
                    minLen = right - left + 1;
                    start = left;
                }

                need[s[left]]++;

                if (need[s[left]] > 0) {
                    required++;
                }

                left++;
            }
        }

        if (minLen == INT_MAX) {
            return "";
        }

        return s.substr(start, minLen);
    }
};