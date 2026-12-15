class Solution {
public:
    int maxDiffSubArrays(vector<int>& arr) {
        int n = arr.size();

        vector<long long> leftMax(n), leftMin(n);
        vector<long long> rightMax(n), rightMin(n);

        long long curMax = arr[0];
        long long curMin = arr[0];

        leftMax[0] = arr[0];
        leftMin[0] = arr[0];

        for (int i = 1; i < n; i++) {
            curMax = max((long long)arr[i], curMax + arr[i]);
            curMin = min((long long)arr[i], curMin + arr[i]);

            leftMax[i] = max(leftMax[i - 1], curMax);
            leftMin[i] = min(leftMin[i - 1], curMin);
        }

        curMax = arr[n - 1];
        curMin = arr[n - 1];

        rightMax[n - 1] = arr[n - 1];
        rightMin[n - 1] = arr[n - 1];

        for (int i = n - 2; i >= 0; i--) {
            curMax = max((long long)arr[i], curMax + arr[i]);
            curMin = min((long long)arr[i], curMin + arr[i]);

            rightMax[i] = max(rightMax[i + 1], curMax);
            rightMin[i] = min(rightMin[i + 1], curMin);
        }

        long long ans = 0;

        for (int i = 0; i < n - 1; i++) {
            ans = max(ans, leftMax[i] - rightMin[i + 1]);
            ans = max(ans, rightMax[i + 1] - leftMin[i]);
        }

        return (int)ans;
    }
};