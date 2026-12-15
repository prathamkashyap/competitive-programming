class Solution {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        /* Brute force solution 
           TC: O(n*2)
           SC: O()
        */
        // int covered = 0;
        // int n = intervals.size();
        // for (int i=0; i<n; i++) {
        //     for (int j=0; j<n; j++) {
        //         if (i == j) 
        //             continue;

        //         if (intervals[j][0] <= intervals[i][0] && intervals[j][1] >= intervals[i][1]) {
        //             covered++;
        //             break;
        //         }
        //     }
        // }
        // return n - covered;

        /*
        Better Solution
        TC: O(n log n)
        SC {Auxiliary Space}: O(1)
        */

        sort(intervals.begin(), intervals.end(),
             [](vector<int>& a, vector<int>& b) {

                 if (a[0] == b[0])
                     return a[1] > b[1];

                 return a[0] < b[0];
             });

        int remaining = 0;
        int maxEnd = -1;

        for (auto &it : intervals) {

            if (it[1] > maxEnd) {
                remaining++;
                maxEnd = it[1];
            }
        }

        return remaining;
    }
};