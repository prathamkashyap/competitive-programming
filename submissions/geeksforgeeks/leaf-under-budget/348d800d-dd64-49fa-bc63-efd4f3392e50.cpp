/* Binary Tree Node Structure
class Node {
  public:
    int data;
    Node *left;
    Node *right;

    Node(int x) {
        data = x;
        left = nullptr;
        right = nullptr;
    }
};
*/

class Solution {
public:
    void dfs(Node* root, int level, vector<int>& leaves) {
        if (!root)
            return;

        if (!root->left && !root->right) {
            leaves.push_back(level);
            return;
        }

        dfs(root->left, level + 1, leaves);
        dfs(root->right, level + 1, leaves);
    }

    int getCount(Node* root, int k) {
        vector<int> leaves;
        dfs(root, 1, leaves);

        sort(leaves.begin(), leaves.end());

        int count = 0;
        int cost = 0;

        for (int level : leaves) {
            if (cost + level > k)
                break;

            cost += level;
            count++;
        }

        return count;
    }
};