/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
/*
-------------------------------------------------------
Problem 124. Binary Tree Maximum Path Sum

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Tree DP

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
For every node, compute the maximum downward path sum
that can be extended to its parent.

Negative path sums are discarded because they only
decrease the total.

The path passing through the current node can include
both left and right subtrees:

    node.val + left + right

But the value returned to the parent can use only one
side:

    node.val + max(left, right)

-------------------------------------------------------
*/

class Solution {
    private int maxSum = Integer.MIN_VALUE;

    private int dfs(TreeNode root) {
        if (root == null)
            return 0;

        int left = Math.max(0, dfs(root.left));
        int right = Math.max(0, dfs(root.right));

        maxSum = Math.max(maxSum, root.val + left + right);

        return root.val + Math.max(left, right);
    }

    public int maxPathSum(TreeNode root) {
        dfs(root);
        return maxSum;
    }
}