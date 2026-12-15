class Solution {
public:
    void generate(int start, int remaining, int num, vector<int>& ans) {
        if (remaining == 0) {
            ans.push_back(num);
            return;
        }

        for (int d = start; d <= 9; d++) {
            generate(d + 1, remaining - 1, num * 10 + d, ans);
        }
    }

    vector<int> increasingNumbers(int n) {
        vector<int> ans;

        if (n == 1) {
            for (int i = 0; i <= 9; i++)
                ans.push_back(i);
            return ans;
        }

        if (n > 9)
            return ans;

        generate(1, n, 0, ans);
        return ans;
    }
};