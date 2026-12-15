class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // Sort intervals by starting time
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> merged;

        for (auto& interval : intervals) {
            if (merged.empty() || merged.back()[1] < interval[0]) {
                // No overlap, push directly
                merged.push_back(interval);
            } else {
                // Overlap, merge with last interval
                merged.back()[1] = max(merged.back()[1], interval[1]);
            }
        }
        return merged;
    }
};