/*

-------------------------------------------------------
Problem 112. Path Sum

Approach : Recursive DFS
Pattern  : Binary Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Traverse the tree from the root while subtracting each
visited node's value from the target sum. When a leaf
node is reached, check whether the remaining target
equals the leaf's value. If so, a valid root-to-leaf
path exists.

-------------------------------------------------------

*/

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
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root)
            return false;

        if (!root->left && !root->right) {
            return targetSum == root->val;
        }       

        return hasPathSum(root->left, targetSum - root->val) ||
        hasPathSum(root->right, targetSum - root->val);
    }
};