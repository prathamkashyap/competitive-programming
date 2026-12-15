/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
/*
-------------------------------------------------------
Problem 1372. Longest ZigZag Path in a Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Tree DP

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Maintain the lengths of ZigZag paths ending at the
current node from the left and right directions.

For the left child:
    left = right + 1
    right = 0

For the right child:
    left = 0
    right = left + 1

Update the global maximum at every node.

-------------------------------------------------------
*/

class Solution {
public:
    int answer = 0;

    void dfs(TreeNode* root, int left, int right) {
        if (root == nullptr) {
            return;
        }

        answer = max(answer, max(left, right));

        dfs(root->left, right + 1, 0);
        dfs(root->right, 0, left + 1);
    }

    int longestZigZag(TreeNode* root) {
        dfs(root, 0, 0);
        return answer;
    }
};