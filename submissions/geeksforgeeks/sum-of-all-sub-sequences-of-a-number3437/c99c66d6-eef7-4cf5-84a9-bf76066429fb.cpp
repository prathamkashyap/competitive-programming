class Solution {
public:
    int subsequenceSum(string& s) {
        const long long MOD = 1000000007;

        long long digitSum = 0;
        long long power = 1;

        for (char c : s) {
            digitSum = (digitSum + c - '0') % MOD;
        }

        for (int i = 1; i < s.size(); i++) {
            power = (power * 2) % MOD;
        }

        return (digitSum * power) % MOD;
    }
};
