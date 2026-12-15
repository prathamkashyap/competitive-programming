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
    vector<double> averageOfLevels(TreeNode* root) {
        vector<double> ans;

        if (!root)
            return ans;

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            long long sum = 0;

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();

                sum += node->val;

                if (node->left)
                    q.push(node->left);

                if (node->right)
                    q.push(node->right);
            }

            ans.push_back((double)sum / size);
        }

        return ans;
    }
};

/*

-------------------------------------------------------
Problem 637. Average of Levels in Binary Tree

Approach : Breadth-First Search (Level Order Traversal)
Pattern  : Binary Tree, BFS

Time      : O(n)
Aux Space : O(w)
Output    : O(h)

Key Insight:
Traverse the tree level by level using a queue. For
each level, compute the sum of all node values and
divide it by the number of nodes at that level. Store
the resulting average in the answer.

-------------------------------------------------------

*/