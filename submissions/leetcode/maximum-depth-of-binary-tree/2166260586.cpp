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
Problem 104. Maximum Depth of Binary Tree

Approach : Recursive DFS
Pattern  : Tree, Depth-First Search

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
The depth of a node equals one plus the maximum depth
of its left and right subtrees.

    depth(node) = 1 + max(left, right)

For a null node, the depth is 0.

-------------------------------------------------------
*/

class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root)
            return 0;

        return 1 + max(maxDepth(root->left),
                       maxDepth(root->right));
    }
};


// Method	            Time	    Aux Space	    Preferred
// Recursive DFS	    O(n)	    O(h)	        ⭐ Most common
// Iterative BFS	    O(n)	    O(w)	        Good alternative

// // Iterative BFS (Level Order)
// class Solution {
// public:
//     int maxDepth(TreeNode* root) {
//         if (!root)
//             return 0;

//         queue<TreeNode*> q;
//         q.push(root);

//         int depth = 0;
        
//         while (!q.empty()) {
//             int sz = q.size();

//             while (sz--) {
//                 TreeNode* node = q.front();
//                 q.pop();

//                 if (node -> left) {
//                     q.push(node -> left);
//                 }

//                 if (node -> right) {
//                     q.push(node -> right);
//                 }
//             }

//             depth++;
//         }

//         return depth;
//     }
// };