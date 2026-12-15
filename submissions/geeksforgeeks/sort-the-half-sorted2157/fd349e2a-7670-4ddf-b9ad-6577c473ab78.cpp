class Solution {
public:
    void mergeTwoParts(vector<int>& arr) {
        int n = arr.size();
        int split = n;

        for (int i = 1; i < n; i++) {
            if (arr[i] < arr[i - 1]) {
                split = i;
                break;
            }
        }

        if (split == n)
            return;

        vector<int> res;
        res.reserve(n);

        int i = 0, j = split;

        while (i < split && j < n) {
            if (arr[i] <= arr[j])
                res.push_back(arr[i++]);
            else
                res.push_back(arr[j++]);
        }

        while (i < split)
            res.push_back(arr[i++]);

        while (j < n)
            res.push_back(arr[j++]);

        arr = res;
    }
};