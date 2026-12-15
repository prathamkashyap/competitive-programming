class Solution {
public:
    int getCount(string s, int k) {
        vector<int> freq(26, 0);

        for (int i = 0; i < s.size(); i++) {
            if (i == 0 || s[i] != s[i - 1]) {
                freq[s[i] - 'a']++;
            }
        }

        int ans = 0;

        for (int count : freq) {
            if (count == k) {
                ans++;
            }
        }

        return ans;
    }
};