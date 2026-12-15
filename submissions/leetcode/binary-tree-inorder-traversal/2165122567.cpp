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
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> res;
        inorder(root, res);
        return res;
    }
private:
    void inorder(TreeNode* node, vector<int> &res) {
        if (!node) 
            return;
            
        inorder(node->left, res);
        res.push_back(node->val);
        inorder(node->right, res);
    }
};

/*
-------------------------------------------------------
Problem 94. Binary Tree Inorder Traversal

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Inorder Traversal

Time      : O(n)
Aux Space : O(h)
Output    : O(n)

Key Insight:
Inorder traversal visits nodes in this order:

    Left → Root → Right

Recursively traverse the left subtree, add the current
node's value to the result, then recursively traverse
the right subtree.

-------------------------------------------------------
*/