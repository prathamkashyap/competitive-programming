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
}; */

class Solution {
public:
    bool findPath(Node* root, int value, vector<int>& path) {
        if (!root)
            return false;

        if (root->data == value)
            return true;

        path.push_back(0);
        if (findPath(root->left, value, path))
            return true;
        path.pop_back();

        path.push_back(1);
        if (findPath(root->right, value, path))
            return true;
        path.pop_back();

        return false;
    }

    int numberOfTurns(Node* root, int p, int q) {
        vector<int> pathP, pathQ;

        findPath(root, p, pathP);
        findPath(root, q, pathQ);

        int common = 0;

        while (common < (int)pathP.size() &&
               common < (int)pathQ.size() &&
               pathP[common] == pathQ[common]) {
            common++;
        }

        vector<int> directions;

        for (int i = (int)pathP.size() - 1; i >= common; i--) {
            if (pathP[i] == 0)
                directions.push_back(1);
            else
                directions.push_back(0);
        }

        for (int i = common; i < (int)pathQ.size(); i++) {
            if (pathQ[i] == 0)
                directions.push_back(2);
            else
                directions.push_back(3);
        }

        int turns = 0;

        for (int i = 1; i < (int)directions.size(); i++) {
            if (directions[i] != directions[i - 1])
                turns++;
        }

        return turns == 0 ? -1 : turns;
    }
};