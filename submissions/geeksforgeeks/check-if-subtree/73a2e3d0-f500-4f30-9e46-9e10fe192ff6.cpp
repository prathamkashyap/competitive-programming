/* Structure of binary Tree Node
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
    vector<int> serialize(Node* root) {
        vector<int> result;
        stack<Node*> st;

        st.push(root);

        while (!st.empty()) {
            Node* curr = st.top();
            st.pop();

            if (curr == nullptr) {
                result.push_back(-1);
                continue;
            }

            result.push_back(curr->data);

            st.push(curr->right);
            st.push(curr->left);
        }

        return result;
    }

    vector<int> buildLPS(const vector<int>& pattern) {
        int m = pattern.size();
        vector<int> lps(m, 0);

        for (int i = 1, len = 0; i < m;) {
            if (pattern[i] == pattern[len]) {
                lps[i++] = ++len;
            } else if (len > 0) {
                len = lps[len - 1];
            } else {
                lps[i++] = 0;
            }
        }

        return lps;
    }

    bool kmpSearch(const vector<int>& text,
                   const vector<int>& pattern) {
        int n = text.size();
        int m = pattern.size();

        vector<int> lps = buildLPS(pattern);

        int i = 0, j = 0;

        while (i < n) {
            if (text[i] == pattern[j]) {
                i++;
                j++;

                if (j == m) {
                    return true;
                }
            } else if (j > 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }

        return false;
    }

public:
    bool isSubTree(Node* root1, Node* root2) {
        if (root2 == nullptr) {
            return true;
        }

        if (root1 == nullptr) {
            return false;
        }

        vector<int> tree1 = serialize(root1);
        vector<int> tree2 = serialize(root2);

        if (tree2.size() > tree1.size()) {
            return false;
        }

        return kmpSearch(tree1, tree2);
    }
};
