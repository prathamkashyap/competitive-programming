class Solution {
public:
    static const int MOD = 1000000007;
    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {
        vector<int> pos;
        vector<int> digit;

        for (int i=0; i<s.size(); i++) {
            if (s[i] != '0') {
                pos.push_back(i);
                digit.push_back(s[i] - '0');
            }
        }

        int n = digit.size();

        vector<long long> prefNum(n+1, 0);
        vector<long long> prefSum(n+1, 0);
        vector<long long> pow10(n+1, 1);

        for (int i=0; i<n; i++) {
            prefNum[i+1] = (prefNum[i]*10 + digit[i]) % MOD;
            prefSum[i+1] = prefSum[i] + digit[i];
            pow10[i+1] = (pow10[i] * 10) % MOD;
        } 

        vector<int> ans;

        for (auto &q : queries) {
            int l = q[0];
            int r = q[1];

            int L = lower_bound(pos.begin(), pos.end(), l) - pos.begin();
            int R = upper_bound(pos.begin(), pos.end(), r) - pos.begin() - 1;

            if (L > R) {
                ans.push_back(0);
                continue;
            }

            int len = R-L+1;

            long long x = (prefNum[R+1] - prefNum[L] * pow10[len] % MOD + MOD) % MOD;

            long long sum = prefSum[R+1]  - prefSum[L];

            ans.push_back(x * sum % MOD);
        }
        return ans;
    }
};