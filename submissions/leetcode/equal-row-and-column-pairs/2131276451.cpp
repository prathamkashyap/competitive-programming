/*
-------------------------------------------------------
Problem 2352. Equal Row and Column Pairs

Approach : Frequency Map
Pattern  : Matrix / Hash Table

Time      : O(n^2)
Aux Space : O(n^2)
Output    : O(1)

Key Insight:
Store every row in a frequency map. Then construct each
column and add the frequency of that column in the map.

Duplicate rows must be counted separately, so their
frequency directly gives the number of matching pairs.

-------------------------------------------------------
*/

class Solution {
public:
    int equalPairs(vector<vector<int>>& grid) {
        int n = grid.size();

        map<vector<int>, int> frequency;

        for (int i = 0; i < n; i++)
            frequency[grid[i]]++;

        int ans = 0;

        for (int j = 0; j < n; j++) {
            vector<int> column;

            for (int i = 0; i < n; i++)
                column.push_back(grid[i][j]);

            ans += frequency[column];
        }

        return ans;
    }
};