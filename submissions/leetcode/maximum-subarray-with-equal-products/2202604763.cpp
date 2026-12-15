class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            long long product = 1;
            long long g = 0, l = 1;

            for (int j = i; j < n; j++) {
                g = gcd(g, (long long)nums[j]);
                l = lcm(l, (long long)nums[j]);

                product *= nums[j];

                if (product == g * l) {
                    ans = max(ans, j - i + 1);
                }

                if (product > 25200) {
                    break;
                }
            }
        }

        return ans;
    }
};