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
Problem 104. Maximum Depth of Binary Tree

Approach : Recursive DFS
Pattern  : Tree, Depth-First Search

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
The depth of a node equals one plus the maximum depth
of its left and right subtrees.

    depth(node) = 1 + max(left, right)

For a null node, the depth is 0.

-------------------------------------------------------
*/

class Solution {
    public int maxDepth(TreeNode root) {
        if (root == null)
            return 0;

        return 1 + Math.max(
            maxDepth(root.left),
            maxDepth(root.right)
        );
    }
}