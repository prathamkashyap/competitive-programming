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
    void dfs(TreeNode* root, vector<int>& leaves) {
        if (root == nullptr) {
            return;
        }

        if (root->left == nullptr && root->right == nullptr) {
            leaves.push_back(root->val);
            return;
        }

        dfs(root->left, leaves);
        dfs(root->right, leaves);
    }

    bool leafSimilar(TreeNode* root1, TreeNode* root2) {
        vector<int> leaves1;
        vector<int> leaves2;

        dfs(root1, leaves1);
        dfs(root2, leaves2);

        return leaves1 == leaves2;

    }
};

/*
-------------------------------------------------------
Problem 872. Leaf-Similar Trees

Approach : Recursive DFS
Pattern  : Binary Tree, Depth-First Search

Time      : O(n + m)
Aux Space : O(h1 + h2)
Output    : O(n + m)

Key Insight:
Collect the leaf values of both trees from left to
right.

If the two leaf sequences are identical, the trees
are leaf-similar.

DFS visits the left subtree before the right subtree,
so the leaf values are collected in the required order.

-------------------------------------------------------
*/