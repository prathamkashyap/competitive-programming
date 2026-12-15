/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        int maxSum = INT_MIN;
        maxPathSumDFS(root, maxSum);
        return maxSum;
    }
    
private:
    int maxPathSumDFS(TreeNode* node, int& maxSum) {
        if (!node) return 0;
        
        int leftMax = max(0, maxPathSumDFS(node->left, maxSum));
        int rightMax = max(0, maxPathSumDFS(node->right, maxSum));
        
        maxSum = max(maxSum, leftMax + rightMax + node->val);
        
        return max(leftMax, rightMax) + node->val;
    }
};

/*

-------------------------------------------------------
Problem 124. Binary Tree Maximum Path Sum

Approach : Recursive DFS
Pattern  : Binary Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
For each node, compute the maximum downward path sum
that can be extended to its parent. Negative path sums
are discarded since they would only decrease the total.
Simultaneously, update a global maximum considering the
path passing through the current node, which may include
both left and right subtrees.

-------------------------------------------------------

*/
