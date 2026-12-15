class Solution {
  public:
    long missingNum(vector<int>& arr) {
        long n = arr.size();
        long total = (n + 1) * (n + 2) / 2;
        long sum = 0;
        for(long i = 0; i < n; i++)
            sum += arr[i];
        return total - sum;
    }
};