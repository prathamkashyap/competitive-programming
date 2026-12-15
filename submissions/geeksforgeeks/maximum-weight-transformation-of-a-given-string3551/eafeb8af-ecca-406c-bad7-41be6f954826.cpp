class Solution {
public:
    int getMaxWeight(string str) {
        int n = str.size();
        int next1 = 0, next2 = 0;

        for (int i = n - 1; i >= 0; i--) {
            int curr = 1 + next1;

            if (i + 1 < n) {
                int pairWeight = (str[i] != str[i + 1]) ? 4 : 3;
                curr = max(curr, pairWeight + next2);
            }

            next2 = next1;
            next1 = curr;
        }

        return next1;
    }
};