/*
-------------------------------------------------------
Problem : 3963. Create Grid With Exactly One Path
Approach: Greedy Construction
Pattern : Grid Construction

Time      : O(m * n)
Aux Space : O(m * n), including the output grid

Key Insight:
Open the first row and the last column.
Every other cell remains blocked, forcing a unique
path: right across the first row, then down.
-------------------------------------------------------
*/

#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> createGrid(int m, int n) {
        vector<string> grid(m, string(n, '#'));

        grid[0] = string(n, '.');

        for (int i = 0; i < m; i++) {
            grid[i][n - 1] = '.';
        }

        return grid;
    }
};