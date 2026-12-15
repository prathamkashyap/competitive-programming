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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> ans;

        if (!root)
            return ans;

        queue<TreeNode*> q;
        q.push(root);

        bool leftToRight = true;

        while (!q.empty()) {
            int size = q.size();
            vector<int> level(size);

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();

                int index = leftToRight ? i : size - 1 - i;
                level[index] = node->val;

                if (node->left)
                    q.push(node->left);

                if (node->right)
                    q.push(node->right);
            }

            ans.push_back(level);
            leftToRight = !leftToRight;
        }

        return ans;
    }
};

/*

-------------------------------------------------------
Problem 103. Binary Tree Zigzag Level Order Traversal

Approach : Breadth-First Search (Level Order Traversal)
Pattern  : Binary Tree, BFS

Time      : O(n)
Aux Space : O(w)
Output    : O(n)

Key Insight:
Traverse the tree level by level using a queue.
Alternate the traversal direction after each level. For
each node, place its value into the appropriate index
of the current level's array based on the current
direction, avoiding the need to reverse the level after
processing.

-------------------------------------------------------

*/