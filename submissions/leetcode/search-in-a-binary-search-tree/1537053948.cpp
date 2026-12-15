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
 // Recursive Solution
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

// Iterative Solution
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
