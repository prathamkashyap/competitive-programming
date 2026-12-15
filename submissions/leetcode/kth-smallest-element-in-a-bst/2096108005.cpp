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
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* curr = root;

        while (curr || !st.empty()) {
            while (curr) {
                st.push(curr);
                curr = curr->left;
            }

            curr = st.top();
            st.pop();

            if (--k == 0)
                return curr->val;

            curr = curr->right;
        }

        return -1;
    }
};


/*

-------------------------------------------------------
Problem 230. Kth Smallest Element in a BST

Approach : Iterative Inorder Traversal
Pattern  : Binary Search Tree, Stack

Time      : O(h + k)
Aux Space : O(h)
Output    : O(1)

Key Insight:
An inorder traversal of a Binary Search Tree visits
nodes in ascending order. Perform the traversal
iteratively using a stack and decrement k each time a
node is visited. The node where k becomes zero is the
kth smallest element.

-------------------------------------------------------

*/