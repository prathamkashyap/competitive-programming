class Solution {
public:
    long long findSmallest(vector<int>& arr) {
        sort(arr.begin(), arr.end());

        long long smallest = 1;

        for (int num : arr) {
            if (num > smallest) {
                break;
            }

            smallest += num;
        }

        return smallest;
    }
};