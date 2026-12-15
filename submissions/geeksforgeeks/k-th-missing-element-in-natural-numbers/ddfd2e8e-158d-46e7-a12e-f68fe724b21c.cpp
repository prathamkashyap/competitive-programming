class Solution {
public:
    int findKthSmall(vector<int>& arr, int k) {
        make_heap(arr.begin(), arr.end());
        sort_heap(arr.begin(), arr.end());

        int prev = 0;

        for (int x : arr) {
            int missing = x - prev - 1;

            if (k <= missing) {
                return prev + k;
            }

            k -= missing;
            prev = x;
        }

        return prev + k;
    }
};
