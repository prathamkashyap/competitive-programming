class Solution {
public:
    int minSwaps(vector<int>& arr) {
        int n = arr.size();
        int k = count(arr.begin(), arr.end(), 1);

        if (k == 0)
            return -1;

        int cnt = 0;

        for (int i = 0; i < k; i++)
            cnt += arr[i];

        int mx = cnt;

        for (int i = k; i < n; i++) {
            cnt += arr[i] - arr[i - k];
            mx = max(mx, cnt);
        }

        return k - mx;
    }
};