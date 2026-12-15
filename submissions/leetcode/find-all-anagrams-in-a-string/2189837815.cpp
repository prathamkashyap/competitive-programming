class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        int n = s.size();
        int m = p.size();

        if (m > n) {
            return {};
        }

        vector<int> freqP(26, 0);
        vector<int> freqS(26, 0);
        vector<int> ans;

        for (char c : p) {
            freqP[c - 'a']++;
        }

        for (int right = 0; right < n; right++) {
            freqS[s[right] - 'a']++;

            if (right >= m) {
                freqS[s[right - m] - 'a']--;
            }

            if (right >= m - 1 && freqS == freqP) {
                ans.push_back(right - m + 1);
            }
        }

        return ans;
    }
};