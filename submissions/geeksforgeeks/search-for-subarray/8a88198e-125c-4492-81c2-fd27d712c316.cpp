class Solution {
public:
    vector<int> search(vector<int>& a, vector<int>& b) {
        int n = a.size();
        int m = b.size();

        vector<int> lps(m, 0);
        vector<int> ans;

        for (int i = 1, len = 0; i < m;) {
            if (b[i] == b[len]) {
                lps[i++] = ++len;
            } else if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i++] = 0;
            }
        }

        int i = 0, j = 0;

        while (i < n) {
            if (a[i] == b[j]) {
                i++;
                j++;
            }

            if (j == m) {
                ans.push_back(i - m);
                j = lps[j - 1];
            } else if (i < n && a[i] != b[j]) {
                if (j != 0) {
                    j = lps[j - 1];
                } else {
                    i++;
                }
            }
        }

        return ans;
    }
};