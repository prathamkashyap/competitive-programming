/*
-------------------------------------------------------
Problem 114. Flatten Binary Tree to Linked List

Approach : Morris-Style Traversal
Pattern  : Binary Tree, Pointer Manipulation

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
For each node with a left subtree, locate the
rightmost node of that left subtree.

Connect its right pointer to the current node's
original right subtree, move the left subtree to the
right, and set the left pointer to nullptr.

Continue along the right pointers to produce the
preorder traversal in place.

-------------------------------------------------------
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