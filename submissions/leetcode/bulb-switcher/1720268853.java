class Solution {
    public int bulbSwitch(int n) {
        int ans = 0;
        for (int i=1; i<=Math.sqrt(n); i++) {
            if (i*i <= n) ans++;
        }
        return ans;
    }
}