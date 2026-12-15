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
Problem 108. Convert Sorted Array to Binary Search Tree

Approach : Divide and Conquer + Recursion
Pattern  : Binary Tree, BST, Recursion

Time      : O(n)
Aux Space : O(log n)
Output    : O(n)

Key Insight:
Choose the middle element of the sorted array as the
root. Recursively use the left half to construct the
left subtree and the right half to construct the right
subtree. This produces a height-balanced BST.

-------------------------------------------------------
*/

class Solution {
public:
    TreeNode* build(vector<int>& nums, int left, int right) {
        if (left > right)
            return nullptr;

        int mid = left + (right - left) / 2;

        TreeNode* root = new TreeNode(nums[mid]);

        root->left = build(nums, left, mid - 1);
        root->right = build(nums, mid + 1, right);

        return root;
    }

    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return build(nums, 0, nums.size() - 1);
    }
};