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


/*

-------------------------------------------------------
Problem 102. Binary Tree Level Order Traversal

Approach : Breadth-First Search (Level Order Traversal)
Pattern  : Binary Tree, BFS

Time      : O(n)
Aux Space : O(w)
Output    : O(n)

Key Insight:
Traverse the tree level by level using a queue. For
each level, process all nodes currently in the queue,
collect their values, and enqueue their children. Each
level's values form one row of the final answer.

-------------------------------------------------------

*/