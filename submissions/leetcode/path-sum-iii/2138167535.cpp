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
/*
-------------------------------------------------------
Problem 437. Path Sum III

Approach : Prefix Sum + DFS
Pattern  : Binary Tree, Recursion, Hash Map

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Let prefixSum be the sum from the root to the current
node.

A path ending at the current node has sum targetSum
if an earlier prefix sum equals:

    prefixSum - targetSum

The hash map stores the frequency of prefix sums on the
current root-to-node path.

Remove the current prefix sum while backtracking so
that paths from different branches are not mixed.

-------------------------------------------------------
*/

#include <unordered_map>
using namespace std;

class Solution {
public:
    int dfs(TreeNode* root,
            long long prefixSum,
            int targetSum,
            unordered_map<long long, int>& frequency) {
        if (root == nullptr) {
            return 0;
        }

        prefixSum += root->val;

        int paths = frequency[prefixSum - targetSum];

        frequency[prefixSum]++;

        paths += dfs(root->left, prefixSum, targetSum, frequency);
        paths += dfs(root->right, prefixSum, targetSum, frequency);

        frequency[prefixSum]--;

        return paths;
    }

    int pathSum(TreeNode* root, int targetSum) {
        unordered_map<long long, int> frequency;

        frequency[0] = 1;

        return dfs(root, 0, targetSum, frequency);
    }
};