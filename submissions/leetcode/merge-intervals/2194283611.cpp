/*

-------------------------------------------------------
Problem 56. Merge Intervals

Approach : Greedy + Sorting
Pattern  : Intervals

Time      : O(n log n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Sort the intervals by their starting point. Traverse
the sorted intervals and maintain the last merged
interval. If the current interval overlaps with the
last merged interval, extend its ending point;
otherwise, start a new merged interval.

-------------------------------------------------------

*/

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());

        vector<vector<int>> merged;

        for (auto& interval : intervals) {
            if (merged.empty() || merged.back()[1] < interval[0]) {
                merged.push_back(interval);
            }

            else {
                merged.back()[1] = max(merged.back()[1], interval[1]);
            }
        }
        
        return merged;
    }
};