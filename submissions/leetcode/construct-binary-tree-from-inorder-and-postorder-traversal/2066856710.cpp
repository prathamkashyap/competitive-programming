/*
## Complexity Analysis

**Time Complexity:** `O(n)`
- Each node is processed exactly once.
- Hash map provides `O(1)` lookup for inorder indices.

**Space Complexity:** `O(n)`
- `O(n)` for the hash map.
- `O(h)` recursion stack (`h` = tree height).
- Worst case: `O(n)`
- Balanced tree: `O(log n)`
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
    unordered_map<int, int> inorderIndex;
    int postIndex;

    TreeNode* build(vector<int>& postorder, int left, int right) {
        if (left > right)
            return nullptr;
        
        int rootVal = postorder[postIndex--];
        TreeNode* root = new TreeNode(rootVal);

        int mid = inorderIndex[rootVal];

        root->right = build(postorder, mid+1, right);
        root->left = build(postorder, left, mid-1);

        return root;
    }

    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        postIndex = postorder.size() - 1;

        for (int i=0; i<inorder.size(); i++) {
            inorderIndex[inorder[i]] = i;
        }

        return build(postorder, 0, inorder.size()-1);
    }
};