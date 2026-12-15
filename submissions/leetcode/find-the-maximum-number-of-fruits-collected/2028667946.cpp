class Solution {
public:
    int getBestPath(vector<vector<int>>& grid) {
        int n = grid.size();

        vector<int> previousRow(n, -1);
        vector<int> currentRow(n, -1);

        previousRow[n - 1] = grid[0][n - 1];

        for (int row = 1; row < n - 1; row++) {
            fill(currentRow.begin(), currentRow.end(), -1);

            for (int col = 0; col < n; col++) {
                if (previousRow[col] == -1) continue;

                currentRow[col] = max(
                    currentRow[col],
                    previousRow[col] + grid[row][col]
                );

                if (col > 0) {
                    currentRow[col - 1] = max(
                        currentRow[col - 1],
                        previousRow[col] + grid[row][col - 1]
                    );
                }

                if (col < n - 1) {
                    currentRow[col + 1] = max(
                        currentRow[col + 1],
                        previousRow[col] + grid[row][col + 1]
                    );
                }
            }

            swap(previousRow, currentRow);
        }

        return previousRow[n - 1];
    }

    void transpose(vector<vector<int>>& grid) {
        int n = grid.size();

        for (int row = 0; row < n; row++) {
            for (int col = row + 1; col < n; col++) {
                swap(grid[row][col], grid[col][row]);
            }
        }
    }

    int maxCollectedFruits(vector<vector<int>>& fruits) {
        int n = fruits.size();

        int answer = 0;

        for (int i = 0; i < n; i++) {
            answer += fruits[i][i];
        }

        answer += getBestPath(fruits);

        transpose(fruits);

        answer += getBestPath(fruits);

        return answer;
    }
};