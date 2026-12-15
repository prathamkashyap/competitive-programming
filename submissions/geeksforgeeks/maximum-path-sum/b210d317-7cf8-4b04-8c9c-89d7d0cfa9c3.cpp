/* Node Structure
class Node {
    int data;
    Node left;
    Node right;

    Node(int data) {
        this.data = data;
        left = nullptr;
        right = nullptr;
    }
}
*/

class Solution {
public:
    long long ans;

    long long solve(Node* root) {
        if (root == nullptr)
            return LLONG_MIN / 4;

        if (root->left == nullptr && root->right == nullptr)
            return root->data;

        long long left = solve(root->left);
        long long right = solve(root->right);

        if (root->left != nullptr && root->right != nullptr) {
            ans = max(ans, left + right + root->data);
            return root->data + max(left, right);
        }

        if (root->left != nullptr)
            return root->data + left;

        return root->data + right;
    }

    int maxPathSum(Node *root) {
        ans = LLONG_MIN / 4;
        solve(root);

        if (ans == LLONG_MIN / 4)
            return -1;

        return (int)ans;
    }
};