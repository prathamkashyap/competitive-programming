class Solution {
public:
    int numberOfPairs(vector<vector<int>>& points) {
        sort(points.begin(), points.end(), [](auto& a, auto& b){
            return a[0] < b[0] || (a[0] == b[0] && a[1] > b[1]);
        });

        int ans = 0;
        for (int i = 0; i < points.size(); ++i) {
            int maxY = INT_MIN;
            for (int j = i+1; j < points.size(); ++j) {
                if (points[i][1] >= points[j][1] && points[j][1] > maxY) {
                    ++ans;
                    maxY = points[j][1];
                }
            }
        }
    return ans;
    }
};