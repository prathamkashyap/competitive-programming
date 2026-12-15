class Solution {
public:
    // // Optimal Solution
    // int numberOfPairs(vector<vector<int>>& points) {
    //     sort(points.begin(), points.end(), [](auto& a, auto& b){
    //         return a[0] < b[0] || (a[0] == b[0] && a[1] > b[1]);
    //     });

    //     int ans = 0;
    //     for (int i = 0; i < points.size(); ++i) {
    //         int maxY = INT_MIN;
    //         for (int j = i+1; j < points.size(); ++j) {
    //             if (points[i][1] >= points[j][1] && points[j][1] > maxY) {
    //                 ++ans;
    //                 maxY = points[j][1];
    //             }
    //         }
    //     }
    // return ans;
    // }

    // Brute force solution
    int numberOfPairs(vector<vector<int>>& points) {
        int n = points.size(), ans = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                if (points[i][0] <= points[j][0] && points[i][1] >= points[j][1]) {
                    bool valid = true;
                    for (int k = 0; k < n; ++k) {
                        if (k == i || k == j) continue;
                        if (points[k][0] >= points[i][0] && points[k][0] <= points[j][0] && points[k][1] <= points[i][1] && points[k][1] >= points[j][1]) {
                            valid = false;
                            break;
                        }
                    }
                    if (valid) ++ans;
                }
            }
        }
    return ans;
    }
};