class Solution {
public:
    long long sumXOR(vector<int>& arr) {
        long long n = arr.size(), total = 0;
        for (int b = 0; b < 17; b++) {  // arr[i] <= 1e5 < 2^17
            long long ones = 0;
            for (int x : arr) ones += (x >> b) & 1;
            total += ones * (n - ones) * (1LL << b);
        }
        return total;
    }
};