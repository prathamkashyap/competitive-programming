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
Problem 98. Validate Binary Search Tree

Approach : Recursive DFS with Bounds
Pattern  : Binary Search Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Every node must lie within a valid range determined by
its ancestors.

For the left subtree:
    upper bound = current node value

For the right subtree:
    lower bound = current node value

Use strict inequalities because duplicate values are
not allowed in a BST.

-------------------------------------------------------
*/

class Solution {
    private boolean check(TreeNode root, long low, long high) {
        if (root == null)
            return true;

        if (root.val <= low || root.val >= high)
            return false;

        return check(root.left, low, root.val) &&
               check(root.right, root.val, high);
    }

    public boolean isValidBST(TreeNode root) {
        return check(root, Long.MIN_VALUE, Long.MAX_VALUE);
    }
}