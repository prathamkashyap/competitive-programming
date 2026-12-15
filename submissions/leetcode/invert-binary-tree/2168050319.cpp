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
Problem 226. Invert Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Tree Manipulation

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
At every node, swap its left and right children, then
recursively invert both subtrees.

This transforms the tree into its mirror image in place.

-------------------------------------------------------
*/

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root)
            return nullptr;

        swap(root->left, root->right);

        invertTree(root->left);
        invertTree(root->right);

        return root;
    }
};