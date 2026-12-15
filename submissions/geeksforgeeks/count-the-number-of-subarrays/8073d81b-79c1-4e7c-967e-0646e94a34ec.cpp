class Solution {
public:
    long long countAtMost(vector<int>& arr, long long limit) {
        if (limit < 0)
            return 0;

        long long sum = 0;
        long long count = 0;
        int left = 0;

        for (int right = 0; right < (int)arr.size(); right++) {
            sum += arr[right];

            while (sum > limit) {
                sum -= arr[left++];
            }

            count += right - left + 1;
        }

        return count;
    }

    long long countSubarray(vector<int>& arr, int l, int r) {
        return countAtMost(arr, r) - countAtMost(arr, l - 1);
    }
};