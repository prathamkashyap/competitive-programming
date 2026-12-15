class Solution {
public:
    vector<int> productQueries(int n, vector<vector<int>>& queries) {
        vector<int> powers;
        int temp = n, curr = 1;
        const int MOD = 1e9 + 7;
        while (temp) {
            if (temp & 1) powers.push_back(curr);
            temp >>= 1;
            curr <<= 1;
        }
        vector<long long> prefix(powers.size() + 1, 1);
        for (int i = 0; i < powers.size(); ++i)
            prefix[i + 1] = (prefix[i] * powers[i]) % MOD;
        
        vector<int> res;
        for (auto &q : queries) {
            int l = q[0], r = q[1];
            long long prod = prefix[r + 1] * powmod(prefix[l], MOD - 2, MOD) % MOD;
            res.push_back(prod);
        }
        return res;
    }
    
    long long powmod(long long x, long long n, long long mod) {
        long long res = 1;
        while (n) {
            if (n & 1) res = (res * x) % mod;
            x = (x * x) % mod;
            n >>= 1;
        }
        return res;
    }
};
