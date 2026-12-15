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
class Solution {
public:
    int leftHeight(TreeNode* node) {
        int h = 0;
        while (node) {
            h++;
            node = node->left;
        }
        return h;
    }

    int rightHeight(TreeNode* node) {
        int h = 0;
        while (node) {
            h++;
            node = node->right;
        }
        return h;
    }

    int countNodes(TreeNode* root) {
        if (!root)
            return 0;
        
        int lh = leftHeight(root);
        int rh = rightHeight(root);

        if (lh == rh)
            return (1 << lh) - 1;

        return 1 + countNodes(root->left) + countNodes(root->right);
    }
};

// -------------------------------------------------------
// Problem 222. Count Complete Tree Nodes

// Approach : Height Comparison + Recursion
// Pattern  : Complete Binary Tree, Divide and Conquer

// Time      : O(log² n)
// Aux Space : O(log n)
// Output    : O(1)

// Key Insight:
// For a complete binary tree, if the heights of the
// leftmost and rightmost paths are equal, the subtree is
// a perfect binary tree. Its node count is 2^h - 1.
// Otherwise, recursively count the left and right
// subtrees.

// -------------------------------------------------------