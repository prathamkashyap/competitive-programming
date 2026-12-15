class Solution {
public:
    int maxSubstring(string S) {
        int curr = 0;
        int ans = INT_MIN;

        for (char c : S) {
            curr += (c == '0') ? 1 : -1;
            ans = max(ans, curr);

            if (curr < 0)
                curr = 0;
        }

        return ans;
    }
};