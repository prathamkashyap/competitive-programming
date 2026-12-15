/*
## Complexity Analysis

**Time Complexity:** `O(n)`
- Each node is visited exactly once during the inorder traversal.

**Space Complexity:** `O(h)`
- Recursive call stack, where `h` is the height of the BST.
- Worst case: `O(n)` (skewed tree).
- Best/Average case: `O(log n)` (balanced BST).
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
    TreeNode* prev = nullptr;
    int ans = INT_MAX;

    void inorder(TreeNode* root) {
        if (!root)
            return;

        inorder(root->left);

        if (prev)
            ans = min(ans, root->val - prev->val);

        prev = root;

        inorder(root->right);
    }

    int getMinimumDifference(TreeNode* root) {
        inorder(root);
        return ans;
    }
};