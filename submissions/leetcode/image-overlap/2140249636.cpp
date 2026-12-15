/*
-------------------------------------------------------
Problem 835. Image Overlap

Approach : Hash Map of Translation Offsets
Pattern  : Matrix, Coordinate Difference, Frequency Map

Time      : O(n^4)
Aux Space : O(n^2)
Output    : O(1)

Key Insight:
For every pair of cells containing 1, one from each
image, calculate the translation offset required to
align them.

If multiple pairs have the same offset, all those pairs
can overlap after applying that translation.

Therefore, the maximum frequency of any offset is the
maximum possible overlap.

-------------------------------------------------------
*/

class Solution {
public:
    int largestOverlap(vector<vector<int>>& img1, vector<vector<int>>& img2) {
        int n = img1.size();
        unordered_map<int, int> freq;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (img1[i][j] == 0)
                    continue;

                for (int x = 0; x < n; x++) {
                    for (int y = 0; y < n; y++) {
                        if (img2[x][y] == 0)
                            continue;

                        int dx = i - x;
                        int dy = j - y;

                        int key = dx * 100 + dy;

                        freq[key]++;
                        ans = max(ans, freq[key]);
                    }
                }
            }
        }

        return ans;
    }
};