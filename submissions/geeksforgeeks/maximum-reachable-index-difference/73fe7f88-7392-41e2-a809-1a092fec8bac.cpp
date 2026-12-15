class Solution {
public:
    int maxIndexDifference(string &s) {
        vector<int> best(26, -1);
        int ans = -1;

        for (int i = (int)s.size() - 1; i >= 0; i--) {
            int c = s[i] - 'a';

            int reach = i;

            // Current character can jump to the next alphabet character.
            if (c < 25 && best[c + 1] != -1)
                reach = best[c + 1];

            // Keep the farthest reachable index for this character.
            best[c] = max(best[c], reach);

            // Starting point must be 'a'.
            if (c == 0)
                ans = max(ans, reach - i);
        }

        return ans;
    }
};