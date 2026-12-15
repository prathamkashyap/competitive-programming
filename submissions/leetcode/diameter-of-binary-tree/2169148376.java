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
Problem 543. Diameter of Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, Tree DP

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
The longest path passing through a node has length:

    leftHeight + rightHeight

Update the global diameter using this sum.

Return the height to the parent:

    1 + max(leftHeight, rightHeight)

The diameter is measured in edges, not nodes.

-------------------------------------------------------
*/

class Solution {
    private int diameter;

    private int height(TreeNode root) {
        if (root == null)
            return 0;

        int left = height(root.left);
        int right = height(root.right);

        diameter = Math.max(diameter, left + right);

        return 1 + Math.max(left, right);
    }

    public int diameterOfBinaryTree(TreeNode root) {
        diameter = 0;
        height(root);
        return diameter;
    }
}