/*
// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;
    
    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};
*/

class Solution {
public:
    Node* build(vector<vector<int>>& grid, int r, int c, int size) {
        int value = grid[r][c];
        bool same = true;

        for (int i=r; i<r+size; i++) {
            for (int j=c; j<c+size; j++) {
                if (grid[i][j] != value) {
                    same = false;
                    break;
                }
            }

            if (!same)
                break;
        }
        if (same)
            return new Node(value, true);

        int half = size / 2;

        Node* topLeft = build(grid, r, c, half);
        Node* topRight = build(grid, r, c + half, half);
        Node* bottomLeft = build(grid, r + half, c, half);
        Node* bottomRight = build(grid, r + half, c + half, half);

        return new Node(
            true,
            false,
            topLeft,
            topRight,
            bottomLeft,
            bottomRight
        );
    }

    Node* construct(vector<vector<int>>& grid) {
        return build(grid, 0, 0, grid.size());
    }
};

/*
-------------------------------------------------------
Problem 427. Construct Quad Tree

Approach : Divide and Conquer + Recursion
Pattern  : Recursion, Quad Tree, Matrix

Time      : O(n² log n) worst case
Aux Space : O(log n) recursion stack
Output    : O(n²) in the worst case

Key Insight:
For each square region, determine whether all cells have
the same value. If they do, create a leaf node. Otherwise,
split the region into four equal quadrants and recursively
construct the four children.

-------------------------------------------------------
*/