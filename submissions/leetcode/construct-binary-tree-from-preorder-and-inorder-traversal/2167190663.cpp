/*
-------------------------------------------------------
Problem 105. Construct Binary Tree from Preorder and
Inorder Traversal

Approach : Recursive DFS + Hash Map
Pattern  : Binary Tree, Recursion, Divide and Conquer

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Preorder gives the root before its children.
Inorder separates the left and right subtrees.

Store each value's index in inorder using a hash map.
Use a shared preorder pointer to select the next root.

For each root:
- Build the left subtree from [left, mid - 1].
- Build the right subtree from [mid + 1, right].

-------------------------------------------------------
*/

class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        unordered_map<int, int> inorderIndex;

        for (int i = 0; i < inorder.size(); i++) {
            inorderIndex[inorder[i]] = i;
        }

        int preIndex = 0;

        function<TreeNode*(int, int)> build =
            [&](int left, int right) -> TreeNode* {
                if (left > right)
                    return nullptr;

                int rootVal = preorder[preIndex++];
                TreeNode* root = new TreeNode(rootVal);

                int mid = inorderIndex[rootVal];

                root->left = build(left, mid - 1);
                root->right = build(mid + 1, right);

                return root;
            };

        return build(0, static_cast<int>(inorder.size()) - 1);
    }
};