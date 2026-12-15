class Solution {
public:
    int firstElementKTime(vector<int>& arr, int k) {
        vector<int> freq(1000001, 0);

        for (int num : arr) {
            freq[num]++;

            if (freq[num] == k) {
                return num;
            }
        }

        return -1;
    }
};