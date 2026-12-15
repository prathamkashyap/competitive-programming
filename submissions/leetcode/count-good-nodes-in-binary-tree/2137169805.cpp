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
    int dfs(TreeNode* root, int maxVal) {
        if (root == nullptr) {
            return 0;
        }

        int good = 0;

        if (root->val >= maxVal) {
            good = 1;
        }

        maxVal = max(maxVal, root->val);

        good += dfs(root->left, maxVal);
        good += dfs(root->right, maxVal);

        return good;
    }

    int goodNodes(TreeNode* root) {
        return dfs(root, root->val);
    }
};

/*
-------------------------------------------------------
Problem 1448. Count Good Nodes in Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Path Maximum

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
For every node, keep track of the maximum value seen
on the path from the root to that node.

If node->val >= maxVal, the node is good.

Then update maxVal and pass it to both children.

-------------------------------------------------------
*/