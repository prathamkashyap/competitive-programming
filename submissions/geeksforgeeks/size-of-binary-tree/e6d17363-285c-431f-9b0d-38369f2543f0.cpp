/* Node Structure
class Node {
public:
    int data;
    struct Node* left;
    struct Node* right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
public:
    int getSize(Node* root) {
        if (!root) return 0;
        int count = 0;
        stack<Node*> st;
        st.push(root);
        while (!st.empty()) {
            Node* cur = st.top();
            st.pop();
            count++;
            if (cur->left) st.push(cur->left);
            if (cur->right) st.push(cur->right);
        }
        return count;
    }
};