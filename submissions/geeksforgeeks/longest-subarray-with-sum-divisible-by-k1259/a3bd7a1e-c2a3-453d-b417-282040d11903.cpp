class Solution {
public:
    int longestSubarrayDivK(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> first(k, -2);

        first[0] = -1;

        long long sum = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            sum += arr[i];

            int rem = ((sum % k) + k) % k;

            if (first[rem] == -2) {
                first[rem] = i;
            } else {
                ans = max(ans, i - first[rem]);
            }
        }

        return ans;
    }
};