/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode(int x) { val = x; }
 * }
 */
/*
-------------------------------------------------------
Problem 236. Lowest Common Ancestor of a Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Divide and Conquer

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
If the current node is null or matches p or q,
return it.

Recursively search both subtrees:
- If both results are non-null, the current node is
  the LCA.
- Otherwise, propagate the non-null result upward.

-------------------------------------------------------
*/

class Solution {
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || root == p || root == q)
            return root;

        TreeNode left = lowestCommonAncestor(root.left, p, q);
        TreeNode right = lowestCommonAncestor(root.right, p, q);

        if (left != null && right != null)
            return root;

        return left != null ? left : right;
    }
}