class Solution {
public:
    long long maximumSubarray(vector<int>& arr) {
        long long normal = arr[0];
        long long squared = 1LL * arr[0] * arr[0];
        long long ans = max(normal, squared);

        for (int i = 1; i < arr.size(); i++) {
            long long x = arr[i];
            long long prevNormal = normal;

            normal = max(x, normal + x);

            squared = max({
                x * x,
                prevNormal + x * x,
                squared + x
            });

            ans = max({ans, normal, squared});
        }

        return ans;
    }
};