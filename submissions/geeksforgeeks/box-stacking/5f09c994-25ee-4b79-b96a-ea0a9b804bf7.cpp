class Solution {
public:
    int maxHeight(vector<int> &height, vector<int> &width, vector<int> &length) {
        int n = height.size();

        vector<vector<int>> boxes;
        boxes.reserve(6 * n);

        for (int i = 0; i < n; i++) {
            int a = height[i];
            int b = width[i];
            int c = length[i];

            boxes.push_back({a, b, c});
            boxes.push_back({a, c, b});
            boxes.push_back({b, a, c});
            boxes.push_back({b, c, a});
            boxes.push_back({c, a, b});
            boxes.push_back({c, b, a});
        }

        sort(boxes.begin(), boxes.end(), [](const vector<int>& a, const vector<int>& b) {
            if (a[0] != b[0])
                return a[0] > b[0];
            if (a[1] != b[1])
                return a[1] > b[1];
            return a[2] > b[2];
        });

        int m = boxes.size();
        vector<int> dp(m);

        int ans = 0;

        for (int i = m - 1; i >= 0; i--) {
            dp[i] = boxes[i][2];

            for (int j = i + 1; j < m; j++) {
                if (boxes[i][0] > boxes[j][0] &&
                    boxes[i][1] > boxes[j][1]) {
                    dp[i] = max(dp[i], boxes[i][2] + dp[j]);
                }
            }

            ans = max(ans, dp[i]);
        }

        return ans;
    }
};