class Solution {
public:
    int maxArea(vector<int>& height) {
        int n = height.size();
        if (n < 3)
            return 0;

        int left = 0, right = n - 1;
        long long ans = 0;

        while (left < right) {
            long long area = 1LL * min(height[left], height[right])
                           * (right - left - 1);

            ans = max(ans, area);

            if (height[left] < height[right])
                left++;
            else
                right--;
        }

        return (int)ans;
    }
};