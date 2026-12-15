class Solution {
public:
// Using a simulation-like approach with a vector tracking each day’s newly informed people
    int peopleAwareOfSecret(int n, int delay, int forget) {
        const int MOD = 1e9 + 7;
        vector<long long> newSecrets(n+1, 0);
        newSecrets[1] = 1;

        long long total = 1;
        long long sharing = 0;

        for (int day = 2; day <= n; day++) {
            int startSharingDay = day - delay;
            int forgetDay = day - forget;

            if (startSharingDay > 0) {
                sharing = (sharing + newSecrets[startSharingDay]) % MOD;
            }
            if (forgetDay > 0) {
                sharing = (sharing - newSecrets[forgetDay] + MOD) % MOD;
                total = (total - newSecrets[forgetDay] + MOD) % MOD;
            }
            newSecrets[day] = sharing;
            total = (total + newSecrets[day]) % MOD;
        }
        return total;
    }
};