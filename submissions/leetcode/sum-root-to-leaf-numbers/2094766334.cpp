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
    int dfs(TreeNode* root, int current) {
        if (!root)
            return 0;
        
        current = current * 10 + root->val;

        if (!root->left && !root->right)
            return current;

        return dfs(root->left, current) + dfs(root->right, current);
    }

    int sumNumbers(TreeNode* root) {
        return dfs(root, 0);
    }
};

/*

-------------------------------------------------------
Problem 129. Sum Root to Leaf Numbers

Approach : Recursive DFS
Pattern  : Binary Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Perform a DFS while maintaining the number represented
by the current root-to-node path. At each node,
multiply the accumulated value by 10 and add the
current digit. When a leaf node is reached, the
constructed number is complete and contributes to the
final sum.

-------------------------------------------------------

*/