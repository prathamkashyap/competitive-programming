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
Problem 226. Invert Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Tree Manipulation

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
At every node, swap its left and right children, then
recursively invert both subtrees.

This transforms the tree into its mirror image in place.

-------------------------------------------------------
*/

class Solution {
    public TreeNode invertTree(TreeNode root) {
        if (root == null)
            return null;

        TreeNode temp = root.left;
        root.left = root.right;
        root.right = temp;

        invertTree(root.left);
        invertTree(root.right);

        return root;
    }
}