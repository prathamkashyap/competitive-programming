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

class BSTIterator {
private:
    stack<TreeNode*> st;

    void pushLeft(TreeNode* node) {
        while (node) {
            st.push(node);
            node = node->left;
        }
    }

public:
    BSTIterator(TreeNode* root) {
        pushLeft(root);
    }

    int next() {
        TreeNode* node = st.top();
        st.pop();

        if (node->right)
            pushLeft(node->right);

        return node->val;
    }

    bool hasNext() {
        return !st.empty();
    }
};

/**
 * Your BSTIterator object will be instantiated and called as such:
 * BSTIterator* obj = new BSTIterator(root);
 * int param_1 = obj->next();
 * bool param_2 = obj->hasNext();
 */

 /*

-------------------------------------------------------
Problem 173. Binary Search Tree Iterator

Approach : Stack (Lazy Inorder Traversal)
Pattern  : Binary Search Tree, Stack

Time      : O(1) Amortized per operation
Aux Space : O(h)
Output    : O(1)

Key Insight:
Maintain a stack containing the path to the next
smallest element. Initially, push all left descendants
of the root. Each call to next() pops the smallest
node, then pushes the leftmost path of its right
subtree. This simulates inorder traversal without
storing all nodes.

-------------------------------------------------------

 */