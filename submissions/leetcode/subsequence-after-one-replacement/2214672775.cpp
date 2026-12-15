#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // pref[k] = earliest index in t matching s[0..k-1], or -1 if impossible
        vector<int> pref(n + 1, -1);
        pref[0] = -1;
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j == m) break;
            pref[i + 1] = j;
            ++j;
        }

        // Already a subsequence without any replacement
        if (pref[n] != -1) {
            return true;
        }

        // suff[k] = latest index in t matching s[k..n-1], or -1 if impossible
        vector<int> suff(n + 1, -1);
        suff[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j < 0) break;
            suff[i] = j;
            --j;
        }

        // Try replacing s[i] and check for at least one unused character in t
        // strictly between pref[i] and suff[i + 1]
        for (int i = 0; i < n; ++i) {
            int left = pref[i];
            int right = suff[i + 1];
            if ((i == 0 || left != -1) && (i + 1 == n || right != -1)) {
                if (left + 1 < right) {
                    return true;
                }
            }
        }

        return false;
    }
};
