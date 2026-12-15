class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> result;
        if (s.size() < p.size()) return result;

        vector<int> pFreq(26, 0), sFreq(26, 0);

        for (char c : p) pFreq[c - 'a']++;

        for (int i = 0; i < s.size(); ++i) {
            sFreq[s[i] - 'a']++;

            if (i >= p.size())
                sFreq[s[i - p.size()] - 'a']--;

            if (sFreq == pFreq)
                result.push_back(i - p.size() + 1);
        }
        return result;
    }
};
