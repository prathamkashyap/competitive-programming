#include <algorithm>
#include <climits>
#include <string>

using namespace std;

class Solution {
  public:
    int smallestSubstring(string &s) {
        int n = static_cast<int>(s.size());
        int cnt[3] = {0, 0, 0};
        int distinct = 0;
        int left = 0;
        int ans = INT_MAX;

        for (int right = 0; right < n; ++right) {
            int idx = s[right] - '0';
            if (cnt[idx] == 0) {
                ++distinct;
            }
            ++cnt[idx];

            while (distinct == 3) {
                ans = min(ans, right - left + 1);
                int l_idx = s[left] - '0';
                --cnt[l_idx];
                if (cnt[l_idx] == 0) {
                    --distinct;
                }
                ++left;
            }
        }

        return (ans == INT_MAX) ? -1 : ans;
    }
};
