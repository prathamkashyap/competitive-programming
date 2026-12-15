class Solution {
public:
    int maxSumSubarray(vector<int>& arr) {
        int n = arr.size();

        long long noDelete = arr[0];
        long long deleted = LLONG_MIN / 4;
        long long ans = arr[0];

        for (int i = 1; i < n; i++) {
            long long newDeleted = max(noDelete, deleted + arr[i]);
            long long newNoDelete = max((long long)arr[i],
                                        noDelete + arr[i]);

            noDelete = newNoDelete;
            deleted = newDeleted;

            ans = max(ans, max(noDelete, deleted));
        }

        return (int)ans;
    }
};