class Solution {
public:
    int binarySearchable(vector<int>& arr) {
        int n = arr.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            int l = 0, r = n - 1;
            int target = arr[i];

            while (l <= r) {
                int mid = l + (r - l) / 2;

                if (arr[mid] == target) {
                    ans++;
                    break;
                } else if (arr[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }

        return ans;
    }
};