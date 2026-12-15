class Solution {
public:
    bool kSubstr(string &s, int k) {
        int n = s.size();

        if (n % k != 0)
            return false;

        unordered_map<string, int> freq;
        int maxFreq = 0;

        for (int i = 0; i < n; i += k) {
            string block = s.substr(i, k);
            maxFreq = max(maxFreq, ++freq[block]);
        }

        return maxFreq >= n / k - 1;
    }
};