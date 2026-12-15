class Solution {
public:
    int solve(int n, string s) {
        int active = 0;
        int rejected = 0;
        int state[26] = {};

        for (char c : s) {
            int x = c - 'A';

            if (state[x] == 0) {
                if (active < n) {
                    state[x] = 1;
                    active++;
                } else {
                    state[x] = 2;
                    rejected++;
                }
            } else {
                if (state[x] == 1)
                    active--;
            }
        }

        return rejected;
    }
};