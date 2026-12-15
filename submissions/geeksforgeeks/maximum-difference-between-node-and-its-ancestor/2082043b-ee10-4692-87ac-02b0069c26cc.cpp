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
    void dfs(Node* root, int maxAnc, int &ans) {
        if (!root)
            return;
        
        if (root != nullptr && root->data != maxAnc)
            ans = max(ans, maxAnc - root->data);
            
        maxAnc = max(maxAnc, root->data);
        
        dfs(root->left, maxAnc, ans);
        dfs(root->right, maxAnc, ans);
    }
    
    int maxDiff(Node* root) {
        int ans = INT_MIN;
        
        dfs(root->left, root->data, ans);
        dfs(root->right, root->data, ans);
        
        return ans;
    }
};