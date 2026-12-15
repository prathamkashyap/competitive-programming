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
Problem 1161. Maximum Level Sum of a Binary Tree

Approach : Breadth-First Search
Pattern  : Binary Tree, Level Order Traversal

Time      : O(n)
Aux Space : O(w)
Output    : O(1)

Key Insight:
Process the tree level by level and calculate the sum
of every level. If the current level sum is greater
than the maximum sum found so far, update the answer.

Use a strict comparison so that the first level with
the maximum sum is retained.

-------------------------------------------------------
*/

class Solution {
public:
    int maxLevelSum(TreeNode* root) {
        queue<TreeNode*> q;
        q.push(root);

        int maxSum = INT_MIN;
        int ans = 1;
        int level = 1;

        while (!q.empty()) {
            int size = q.size();
            int sum = 0;

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();

                sum += node->val;

                if (node->left)
                    q.push(node->left);

                if (node->right)
                    q.push(node->right);
            }

            if (sum > maxSum) {
                maxSum = sum;
                ans = level;
            }

            level++;
        }

        return ans;
    }
};