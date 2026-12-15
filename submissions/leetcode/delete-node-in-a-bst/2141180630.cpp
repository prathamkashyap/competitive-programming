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
Problem 450. Delete Node in a BST

Approach : Recursive BST Deletion
Pattern  : Binary Search Tree

Time      : O(h)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Use the BST property to locate the node.

Once found:
- No child  -> return nullptr
- One child -> return the existing child
- Two children -> replace the node's value with its
  inorder successor and recursively delete the successor.

The inorder successor is the smallest node in the
right subtree.

-------------------------------------------------------
*/

class Solution {
public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (!root)
            return root;

        if (key < root->val) {
            root->left = deleteNode(root->left, key);
        }
        else if (key > root->val) {
            root->right = deleteNode(root->right, key);
        }
        else {
            if (!root->left)
                return root->right;

            if (!root->right)
                return root->left;

            TreeNode* successor = root->right;

            while (successor->left)
                successor = successor->left;

            root->val = successor->val;
            root->right = deleteNode(root->right, successor->val);
        }

        return root;
    }
};