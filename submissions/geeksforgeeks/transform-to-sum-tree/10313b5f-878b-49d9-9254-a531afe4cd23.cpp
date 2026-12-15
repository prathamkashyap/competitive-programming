/* Structure for Tree Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};
*/

class Solution {
public:
    int solve(Node* root) {
        if (root == nullptr) return 0;

        int original = root->data;

        int leftSum = solve(root->left);
        int rightSum = solve(root->right);

        root->data = leftSum + rightSum;

        return original + root->data;
    }

    void toSumTree(Node* node) {
        solve(node);
    }
};