class Solution {
public:
    int minToggle(vector<int>& arr) {
        int n = arr.size();
        int ones = 0, zeros = 0;

        for (int x : arr) {
            if (x == 0)
                zeros++;
        }

        int ans = zeros;

        for (int i = 0; i < n; i++) {
            if (arr[i] == 1)
                ones++;
            else
                zeros--;

            ans = min(ans, ones + zeros);
        }

        return ans;
    }
};