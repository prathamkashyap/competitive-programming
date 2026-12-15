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
    bool check(TreeNode* root, long long low, long long high) {
        if (!root)
            return true;
        
        if (root -> val <= low || root -> val >= high)
            return false;
        
        return check(root->left, low, root->val) &&
            check (root->right, root->val, high);
    }
    bool isValidBST(TreeNode* root) {
        return check(root, LLONG_MIN, LLONG_MAX);
    }
};

/*
-------------------------------------------------------
Problem 98. Validate Binary Search Tree

Approach : Recursive DFS with Bounds
Pattern  : Binary Search Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Every node must lie within a valid range determined by
its ancestors. For the left subtree, the current node
becomes the upper bound. For the right subtree, it
becomes the lower bound. Strict inequalities are used
because duplicate values are not allowed in a BST.

-------------------------------------------------------
*/