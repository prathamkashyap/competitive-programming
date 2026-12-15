class Solution {
public:
    int countAlwaysFound(vector<int>& arr) {
        int n = arr.size();
        if (n == 0)
            return 0;

        vector<int> leftMax(n);
        leftMax[0] = arr[0];

        for (int i = 1; i < n; i++)
            leftMax[i] = max(leftMax[i - 1], arr[i]);

        int rightMin = arr[n - 1];
        int ans = 0;

        if (arr[n - 1] == leftMax[n - 1])
            ans++;

        for (int i = n - 2; i >= 0; i--) {
            if (arr[i] == leftMax[i] && arr[i] < rightMin)
                ans++;

            rightMin = min(rightMin, arr[i]);
        }

        return ans;
    }
};