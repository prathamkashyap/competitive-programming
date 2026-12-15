/*

-------------------------------------------------------
Problem 114. Flatten Binary Tree to Linked List

Approach : Morris Traversal
Pattern  : Binary Tree

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
For each node with a left subtree, locate the
rightmost node of that left subtree. Connect its right
pointer to the current node's original right subtree,
move the left subtree to the right, and set the left
pointer to nullptr. Repeating this process flattens the
tree into a linked list following preorder traversal.

-------------------------------------------------------

*/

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
    void flatten(TreeNode* root) {
        TreeNode* curr = root;

        while (curr) {
            if (curr->left) {
                TreeNode* prev = curr->left;

                while (prev->right) 
                    prev = prev->right;
                
                prev->right = curr->right;
                curr->right = curr->left;
                curr->left = nullptr;
            }
            curr = curr->right;
        }
    }
};