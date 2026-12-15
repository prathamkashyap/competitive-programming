class Solution {
public:
    int getPosition(int num, int n) {
        int row = n - 1 - (num - 1) / n;
        int col = (num - 1) % n;

        if ((n - 1 - row) % 2 == 1)
            col = n - 1 - col;

        return row * n + col;
    }

    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();

        vector<int> dist(n * n + 1, -1);
        queue<int> q;

        dist[1] = 0;
        q.push(1);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            if (curr == n * n)
                return dist[curr];

            for (int dice = 1; dice <= 6; dice++) {
                int next = curr + dice;

                if (next > n * n)
                    break;

                int index = getPosition(next, n);
                int row = index / n;
                int col = index % n;

                if (board[row][col] != -1)
                    next = board[row][col];

                if (dist[next] == -1) {
                    dist[next] = dist[curr] + 1;
                    q.push(next);
                }
            }
        }

        return -1;
    }
};

/*

-------------------------------------------------------
Problem 909. Snakes and Ladders

Approach : BFS
Pattern  : Graph Traversal, Shortest Path

Time      : O(n²)
Aux Space : O(n²)
Output    : O(1)

Key Insight:
Each board position is treated as a graph node. From
each position, there are at most six possible moves.
Since every move has equal cost, BFS finds the minimum
number of dice rolls needed to reach the final square.

-------------------------------------------------------

*/