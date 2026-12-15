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
Problem 102. Binary Tree Level Order Traversal

Approach : Breadth-First Search
Pattern  : Binary Tree, BFS, Level Order Traversal

Time      : O(n)
Aux Space : O(w)
Output    : O(n)

Key Insight:
Use a queue to process the tree level by level.

At the beginning of each level, store the current queue
size. Process exactly that many nodes, store their values
in one vector, and enqueue their children for the next
level.

-------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;

        if (!root)
            return ans;

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            vector<int> level;

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();

                level.push_back(node->val);

                if (node->left)
                    q.push(node->left);

                if (node->right)
                    q.push(node->right);
            }

            ans.push_back(level);
        }

        return ans;
    }
};