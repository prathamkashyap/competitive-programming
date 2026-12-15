class Solution {
public:
    int maxFrequencyElements(vector<int>& nums) {
        int freq[101] = {0};
        for (int x : nums) ++freq[x];

        int mx = 0;
        for (int f : freq) mx = max(mx, f);

        int ans = 0;
        for (int f : freq) if (f == mx) ans += f;
        return ans;
    }
};