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
Problem 100. Same Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Traverse both trees simultaneously. At each step,
verify that:
1. Both nodes are either null or non-null.
2. Their values are equal.
3. Their left subtrees are identical.
4. Their right subtrees are identical.
If all conditions hold recursively, the trees are the
same.

-------------------------------------------------------

*/
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;
        if (p->val != q->val) return false;
        return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};