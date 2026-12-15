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
    pair<int, int> dfs(TreeNode* root, int& ans) {
        if (root == nullptr) {
            return {0, 0};
        }

        auto left = dfs(root->left, ans);
        auto right = dfs(root->right, ans);

        int sum = left.first + right.first + root->val;
        int count = left.second + right.second + 1;

        if (sum / count == root->val)
            ans++;

        return {sum, count};
    }

    int averageOfSubtree(TreeNode* root) {
        int ans = 0;
        dfs(root, ans);
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 2265. Count Nodes Equal to Average of Subtree

Approach : Post-order DFS
Pattern  : Binary Tree, Recursion, Subtree Sum

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
For every node, calculate the sum and number of nodes
in its left and right subtrees.

Then:

    subtreeSum = leftSum + rightSum + root->val
    subtreeCount = leftCount + rightCount + 1

The subtree average is subtreeSum / subtreeCount.
Integer division automatically performs the required
floor operation.

-------------------------------------------------------
*/