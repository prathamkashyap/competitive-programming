class Solution {
public:
    vector<vector<int>> formCoils(int n) {
        int m = 8 * n * n;
        int total = 16 * n * n;

        vector<int> coil2(m);

        // Generate the bottom-right coil first.
        // This is the reverse of the standard GFG coil construction.
        int curr = 8 * n * n + 2 * n;
        int flag = 1;
        int step = 2;
        int idx = 0;

        vector<int> temp(m);
        temp[0] = curr;
        idx = 1;

        while (idx < m) {
            for (int i = 0; i < step && idx < m; i++) {
                curr -= 4 * n * flag;
                temp[idx++] = curr;
            }

            for (int i = 0; i < step && idx < m; i++) {
                curr += flag;
                temp[idx++] = curr;
            }

            flag *= -1;
            step += 2;
        }

        // Reverse it so Coil 2 starts at bottom-right.
        for (int i = 0; i < m; i++)
            coil2[i] = temp[m - 1 - i];

        // The other coil is formed using complementary values.
        vector<int> coil1(m);

        for (int i = 0; i < m; i++)
            coil1[i] = total + 1 - coil2[i];

        return {coil1, coil2};
    }
};