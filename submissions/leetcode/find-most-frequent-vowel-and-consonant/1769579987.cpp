class Solution {
public:
    int maxFreqSum(string s) {
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }
        auto isVowel = [](char c) {
            return c=='a' || c=='e' || c=='i' || c=='o' || c=='u';
        };
        int maxVowel = 0, maxCons = 0;
        for (int i = 0; i < 26; i++) {
            char c = 'a' + i;
            if (isVowel(c)) {
                maxVowel = max(maxVowel, freq[i]);
            } else {
                maxCons = max(maxCons, freq[i]);
            }
        }
        return maxVowel + maxCons;
    }
};