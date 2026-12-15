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
Problem 101. Symmetric Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Mirror Comparison

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
A tree is symmetric if its left and right subtrees are
mirror images of each other.

For two mirror nodes:
- Both null -> true
- One null -> false
- Values must be equal
- left.left mirrors right.right
- left.right mirrors right.left

-------------------------------------------------------
*/

class Solution {
    private boolean isMirror(TreeNode left, TreeNode right) {
        if (left == null && right == null)
            return true;

        if (left == null || right == null)
            return false;

        return left.val == right.val &&
               isMirror(left.left, right.right) &&
               isMirror(left.right, right.left);
    }

    public boolean isSymmetric(TreeNode root) {
        if (root == null)
            return true;

        return isMirror(root.left, root.right);
    }
}