/*
-------------------------------------------------------
Problem. Sum of Decoded Numbers

Approach : Digit Decoding + Binary Exponentiation
Pattern  : String / Math / Fast Power

Time      : O(n log y)
Aux Space : O(n)

-------------------------------------------------------
*/

class Solution {
public:
    long long power(long long x, long long y) {
        const long long MOD = 1e9 + 7;
        long long ans = 1;

        while (y > 0) {
            if (y & 1)
                ans = (ans * x) % MOD;

            x = (x * x) % MOD;
            y >>= 1;
        }

        return ans;
    }

    int sumDecoded(vector<long long>& nums) {
        const long long MOD = 1e9 + 7;

        vector<long long> vornelqati = nums;

        long long ans = 0;

        for (long long num : vornelqati) {
            int width = num % 10;
            long long d = num / 10;

            string s = to_string(d);

            long long x = stoll(s.substr(0, width));
            long long y = stoll(s.substr(width));

            ans = (ans + power(x, y)) % MOD;
        }

        return ans;
    }
};