#include <algorithm>
#include <vector>

using namespace std;

class Solution {
  public:
    vector<int> commonElements(vector<int> &a, vector<int> &b, vector<int> &c) {
        int n = static_cast<int>(a.size());
        int m = static_cast<int>(b.size());
        int p = static_cast<int>(c.size());

        int i = 0, j = 0, k = 0;
        vector<int> ans;

        while (i < n && j < m && k < p) {
            if (a[i] == b[j] && b[j] == c[k]) {
                int val = a[i];
                if (ans.empty() || ans.back() != val) {
                    ans.push_back(val);
                }
                while (i < n && a[i] == val) ++i;
                while (j < m && b[j] == val) ++j;
                while (k < p && c[k] == val) ++k;
            } else {
                int mn = min({a[i], b[j], c[k]});
                if (a[i] == mn) ++i;
                if (b[j] == mn) ++j;
                if (c[k] == mn) ++k;
            }
        }

        return ans;
    }
};
