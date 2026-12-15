class Solution {
public:
    int maxSum(vector<int>& nums) {
        unordered_map<int, int> maxDigitMap;
        int maxSum = -1;

        for (int num : nums) {
            int maxDigit = getMaxDigit(num);

            if (maxDigitMap.count(maxDigit)) {
                maxSum = max(maxSum, maxDigitMap[maxDigit] + num);
                maxDigitMap[maxDigit] = max(maxDigitMap[maxDigit], num);
            } else {
                maxDigitMap[maxDigit] = num;
            }
        }
        return maxSum;
    }

private:
    int getMaxDigit(int num) {
        int maxDigit = 0;
        while (num > 0) {
            maxDigit = max(maxDigit, num % 10);
            num /= 10;
        }
        return maxDigit;
    }
};
