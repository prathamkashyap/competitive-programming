/* Structure of binary tree Node
class Node {
    public:
    int data;
    Node *left, *right;
    Node(int x) {
        data = x;
        left = right = nullptr;
    }
};
*/

class Solution {
public:
    bool areAnagrams(Node* root1, Node* root2) {
        if (!root1 && !root2)
            return true;

        if (!root1 || !root2)
            return false;

        queue<Node*> q1, q2;
        q1.push(root1);
        q2.push(root2);

        while (!q1.empty() && !q2.empty()) {
            int n1 = q1.size();
            int n2 = q2.size();

            if (n1 != n2)
                return false;

            vector<int> level1, level2;

            for (int i = 0; i < n1; i++) {
                Node* u = q1.front();
                q1.pop();

                level1.push_back(u->data);

                if (u->left)
                    q1.push(u->left);

                if (u->right)
                    q1.push(u->right);

                Node* v = q2.front();
                q2.pop();

                level2.push_back(v->data);

                if (v->left)
                    q2.push(v->left);

                if (v->right)
                    q2.push(v->right);
            }

            sort(level1.begin(), level1.end());
            sort(level2.begin(), level2.end());

            if (level1 != level2)
                return false;
        }

        return q1.empty() && q2.empty();
    }
};