/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- One pass counts the number of active sections.
- One pass constructs the run-length encoded segments.
- One pass scans the segments to compute the maximum gain.

**Space Complexity:** `O(n)`
- In the worst case (e.g., `"101010..."`), the segment list stores `O(n)` runs.

*/

class Solution {
public:
    int maxActiveSectionsAfterTrade(string s) {
        int ones = 0;
        for (char c : s)
            if (c == '1')
                ones++;

        string t = "1" + s + "1";

        vector<pair<char, int>> seg;

        for (char c : t) {
            if (seg.empty() || seg.back().first != c)
                seg.push_back({c, 1});
            else
                seg.back().second++;
        }

        int gain = 0;

        for (int i = 1; i + 1 < seg.size(); i++) {
            if (seg[i].first == '1' &&
                seg[i - 1].first == '0' &&
                seg[i + 1].first == '0') {

                gain = max(gain,
                           seg[i - 1].second + seg[i + 1].second);
            }
        }

        return ones + gain;
    }
};