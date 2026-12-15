class Solution {
public:
    bool isPossible(int n, int m, string s) {
        int r = 0, c = 0;
        int minR = 0, maxR = 0;
        int minC = 0, maxC = 0;

        for (char ch : s) {
            if (ch == 'L')
                c--;
            else if (ch == 'R')
                c++;
            else if (ch == 'D')
                r--;  // D means up, as specified
            else if (ch == 'U')
                r++;  // U means down, as specified

            minR = min(minR, r);
            maxR = max(maxR, r);
            minC = min(minC, c);
            maxC = max(maxC, c);
        }

        return (maxR - minR < n) &&
               (maxC - minC < m);
    }
};