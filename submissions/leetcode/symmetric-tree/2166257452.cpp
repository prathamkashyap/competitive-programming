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
Problem 101. Symmetric Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Mirror Comparison

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
A tree is symmetric if its left and right subtrees are
mirror images of each other.

For two mirror nodes:
- Both null -> true
- One null -> false
- Values must be equal
- left.left mirrors right.right
- left.right mirrors right.left

-------------------------------------------------------
*/

class Solution {
public:
    bool isMirror(TreeNode* left, TreeNode* right) {
        if (!left && !right)
            return true;

        if (!left || !right)
            return false;

        return left->val == right->val &&
               isMirror(left->left, right->right) &&
               isMirror(left->right, right->left);
    }

    bool isSymmetric(TreeNode* root) {
        if (!root)
            return true;

        return isMirror(root->left, root->right);
    }
};