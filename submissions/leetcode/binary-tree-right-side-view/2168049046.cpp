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
Problem 199. Binary Tree Right Side View

Approach : Breadth-First Search
Pattern  : Binary Tree, BFS, Level Order Traversal

Time      : O(n)
Aux Space : O(w)
Output    : O(h)

Key Insight:
Traverse the tree level by level using a queue.

At each level, process exactly the number of nodes
present at the start of that level. Add the last node
processed to the answer.

w = maximum width of the tree
h = height of the tree

-------------------------------------------------------
*/

class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> ans;

        if (!root)
            return ans;

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();

                if (i == size - 1)
                    ans.push_back(node->val);

                if (node->left)
                    q.push(node->left);

                if (node->right)
                    q.push(node->right);
            }
        }

        return ans;
    }
};