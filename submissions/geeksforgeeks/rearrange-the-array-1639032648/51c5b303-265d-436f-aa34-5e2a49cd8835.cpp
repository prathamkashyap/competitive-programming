class Solution {
public:
    int minOperations(vector<int> &b) {
        const long long MOD = 1000000007;

        int n = b.size();
        vector<bool> visited(n, false);

        long long ans = 1;

        for (int i = 0; i < n; i++) {
            if (visited[i])
                continue;

            int cur = i;
            int len = 0;

            while (!visited[cur]) {
                visited[cur] = true;
                cur = b[cur] - 1;
                len++;
            }

            long long g = std::gcd(ans, (long long)len);

            ans = (ans / g) % MOD;
            ans = (ans * len) % MOD;
        }

        return (int)ans;
    }
};