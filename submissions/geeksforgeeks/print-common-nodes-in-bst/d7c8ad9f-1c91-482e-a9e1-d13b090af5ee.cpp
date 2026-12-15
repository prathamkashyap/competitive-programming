/*
struct Node {
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};
*/
class Solution {
  public:
    vector<int> findCommon(Node *r1, Node *r2) {
        vector<int> res;
        stack<Node*> s1, s2;
        Node *a = r1, *b = r2;

        while (true) {
            // Push the left spine so each stack top is the next inorder node
            while (a) { s1.push(a); a = a->left; }
            while (b) { s2.push(b); b = b->left; }

            if (s1.empty() || s2.empty()) break;

            Node *x = s1.top(), *y = s2.top();
            if (x->data == y->data) {
                res.push_back(x->data);
                s1.pop(); s2.pop();
                a = x->right;
                b = y->right;
            } else if (x->data < y->data) {
                s1.pop();
                a = x->right;
            } else {
                s2.pop();
                b = y->right;
            }
        }
        return res;
    }
};