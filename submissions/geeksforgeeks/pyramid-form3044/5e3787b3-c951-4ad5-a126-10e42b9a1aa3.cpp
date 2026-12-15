class Solution {
public:
    int formPyramid(vector<int>& arr) {
        int n = arr.size();

        vector<int> left(n), right(n);

        left[0] = 1;
        for (int i = 1; i < n; i++)
            left[i] = min(arr[i], left[i - 1] + 1);

        right[n - 1] = 1;
        for (int i = n - 2; i >= 0; i--)
            right[i] = min(arr[i], right[i + 1] + 1);

        long long total = 0;
        long long maxKept = 0;

        for (int x : arr)
            total += x;

        for (int i = 0; i < n; i++) {
            int h = min(left[i], right[i]);
            maxKept = max(maxKept, 1LL * h * h);
        }

        return (int)(total - maxKept);
    }
};