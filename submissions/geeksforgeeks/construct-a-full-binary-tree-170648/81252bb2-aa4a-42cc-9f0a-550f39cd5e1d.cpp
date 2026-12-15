/* Structure of Binary Tree Node
class Node {
public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};*/

class Solution {
public:
    Node* build(vector<int>& pre, vector<int>& preMirror,
                unordered_map<int, int>& pos,
                int ps, int pe, int ms, int me) {
        if (ps > pe)
            return nullptr;

        Node* root = new Node(pre[ps]);

        if (ps == pe)
            return root;

        int leftRoot = pre[ps + 1];
        int k = pos[leftRoot];

        int leftSize = me - k + 1;

        root->left = build(pre, preMirror, pos,
                           ps + 1, ps + leftSize,
                           k, me);

        root->right = build(pre, preMirror, pos,
                            ps + leftSize + 1, pe,
                            ms + 1, k - 1);

        return root;
    }

    Node* constructBinaryTree(vector<int>& pre, vector<int>& preMirror) {
        unordered_map<int, int> pos;

        for (int i = 0; i < (int)preMirror.size(); i++)
            pos[preMirror[i]] = i;

        return build(pre, preMirror, pos,
                     0, pre.size() - 1,
                     0, preMirror.size() - 1);
    }
};