class Solution {
  public:
    int palindromicStrings(int n, int k) {
        const long long MOD = 1000000007;
        long long ans = 0;
        long long perm = 1;
        
        for (int r=1; 2 * r <= n && r <= k; r++) {
            perm = (perm * (k - r + 1)) % MOD;
            ans = (ans + perm) % MOD;
            
            if (2 * r + 1 <= n) {
                long long odd = (perm * (k-r)) % MOD;
                ans = (ans + odd) % MOD;
            } 
        }
        
        if (n >= 1)
            ans = (ans + k) % MOD;
            
        return ans;
    }
};