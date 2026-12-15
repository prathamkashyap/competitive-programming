class Solution {
private:
    int getDigitSum(int num) {
        int sum = 0;
        while (num > 0) {
            sum += num % 10;
            num /= 10;
        }
        return sum;
    }
    
public:
    int maximumSum(vector<int>& nums) {
        unordered_map<int, int> maxNumForDigitSum;
        int maxPairSum = -1;
        
        for (int num : nums) {
            int digitSum = getDigitSum(num);
            
            if (maxNumForDigitSum.count(digitSum)) {
                maxPairSum = max(maxPairSum, num + maxNumForDigitSum[digitSum]);
                maxNumForDigitSum[digitSum] = max(maxNumForDigitSum[digitSum], num);
            } else {
                maxNumForDigitSum[digitSum] = num;
            }
        }
        
        return maxPairSum;
    }
};