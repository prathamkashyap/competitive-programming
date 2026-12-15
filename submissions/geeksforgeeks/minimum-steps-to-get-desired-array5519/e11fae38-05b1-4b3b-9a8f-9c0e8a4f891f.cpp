class Solution {
public:
    int countMinOperations(vector<int>& arr) {
        int increments = 0;
        int maxValue = 0;

        for (int x : arr) {
            increments += __builtin_popcount(x);
            maxValue = max(maxValue, x);
        }

        int doubles = 0;

        while (maxValue > 1) {
            maxValue /= 2;
            doubles++;
        }

        return increments + doubles;
    }
};