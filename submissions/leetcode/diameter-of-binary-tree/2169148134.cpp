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
Problem 543. Diameter of Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, Tree DP

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
The longest path passing through a node has length:

    leftHeight + rightHeight

Update the global diameter using this sum.

Return the height to the parent:

    1 + max(leftHeight, rightHeight)

The diameter is measured in edges, not nodes.

-------------------------------------------------------
*/

class Solution {
public:
    int diameter = 0;

    int height(TreeNode* root) {
        if (!root)
            return 0;

        int left = height(root->left);
        int right = height(root->right);

        diameter = max(diameter, left + right);

        return 1 + max(left, right);
    }

    int diameterOfBinaryTree(TreeNode* root) {
        diameter = 0;
        height(root);
        return diameter;
    }
};