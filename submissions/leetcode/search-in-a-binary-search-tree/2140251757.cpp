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
Problem 700. Search in a Binary Search Tree

Approach : Recursive Binary Search
Pattern  : Binary Search Tree

Time      : O(h)
Aux Space : O(h)
Output    : O(1)

Key Insight:
At each node, compare its value with the target.

If the current node is null or contains the target,
return the current node.

If the target is smaller, recursively search the left
subtree. Otherwise, recursively search the right subtree.

-------------------------------------------------------
*/

// class Solution {
// public:
//     TreeNode* searchBST(TreeNode* root, int val) {
//         if (!root || root->val == val)
//             return root;

//         if (val < root->val)
//             return searchBST(root->left, val);

//         return searchBST(root->right, val);
//     }
// };

/*
-------------------------------------------------------
Problem 700. Search in a Binary Search Tree

Approach : Iterative Binary Search
Pattern  : Binary Search Tree

Time      : O(h)
Aux Space : O(1)
Output    : O(1)

Key Insight:
At each node, compare its value with the target.
If the target is smaller, move to the left subtree.
If the target is larger, move to the right subtree.
If the values match, return the current node.

-------------------------------------------------------
*/

class Solution {
public:
    TreeNode* searchBST(TreeNode* root, int val) {
        while (root && root->val != val) {
            if (val < root->val)
                root = root->left;
            else
                root = root->right;
        }

        return root;
    }
};