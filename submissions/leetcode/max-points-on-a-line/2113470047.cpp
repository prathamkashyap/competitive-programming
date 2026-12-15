class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();

        if (n <= 2)
            return n;

        int answer = 0;

        for (int i=0; i<n; i++) {
            unordered_map<string, int> slopeCount;
            int localMax = 0;

            for (int j = i+1; j < n; j++) {
                long long dy = points[j][1] - points[i][1];
                long long dx = points[j][0] - points[i][0];

                if (dx == 0) {
                    dy = 1;
                    dx = 0;
                }
                else if (dy == 0) {
                    dy = 0;
                    dx = 1;
                }
                else {
                    long long g = gcd(abs(dy), abs(dx));
                    dy /= g;
                    dx /= g;

                    if (dx < 0) {
                        dx = -dx;
                        dy = -dy;
                    }
                }

                string key = to_string(dy) + "/" + to_string(dx);
                localMax = max(localMax, ++slopeCount[key]);
            }

            answer = max(answer, localMax + 1);
        }
        return answer;
    }
};

/*
-------------------------------------------------------
Problem 149. Max Points on a Line

Approach : Hash Map + Normalized Slopes
Pattern  : Geometry, Hashing

Time      : O(n² log C)
Aux Space : O(n)

C = coordinate difference

Key Insight:
For each point, calculate the normalized slope to every
other point. Points having the same normalized slope belong
to the same line through the anchor point. The largest slope
frequency + 1 gives the maximum number of collinear points.
-------------------------------------------------------
*/