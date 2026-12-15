/*
-------------------------------------------------------
Problem 2904. Shortest and Lexicographically Smallest
              Beautiful String

Approach : Sliding Window
Pattern  : Two Pointers / String Comparison

Time      : O(n)
Aux Space : O(1)

Key Insight:
Maintain a window containing at most k ones.

Whenever the window contains exactly k ones:
- Shrink it from the left while keeping exactly k ones.
- This gives the shortest possible window ending at `right`.
- Compare it with the best answer found so far.

For equal-length windows, the lexicographically smaller
one is selected.

-------------------------------------------------------
*/

class Solution {
public:
    string shortestBeautifulSubstring(string s, int k) {
        int left = 0;
        int ones = 0;

        string ans = "";

        for (int right = 0; right < s.size(); right++) {
            if (s[right] == '1')
                ones++;

            while (ones > k) {
                if (s[left] == '1')
                    ones--;

                left++;
            }

            if (ones == k) {
                while (s[left] == '0')
                    left++;

                string current = s.substr(left, right - left + 1);

                if (ans.empty() ||
                    current.size() < ans.size() ||
                    (current.size() == ans.size() && current < ans)) {
                    ans = current;
                }
            }
        }

        return ans;
    }
};