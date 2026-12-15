class Solution {
public:
    int countPairs(vector<int>& arr, int k) {
        sort(arr.begin(), arr.end());

        long long ans = 0;
        int left = 0;

        for (int right = 0; right < (int)arr.size(); right++) {
            while (arr[right] - arr[left] >= k)
                left++;

            ans += right - left;
        }

        return ans;
    }
};