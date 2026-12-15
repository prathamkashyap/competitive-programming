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
Problem 94. Binary Tree Inorder Traversal

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Inorder Traversal

Time      : O(n)
Aux Space : O(h)
Output    : O(n)

Key Insight:
Inorder traversal visits nodes in this order:

    Left -> Root -> Right

Recursively traverse the left subtree, add the current
node's value, then recursively traverse the right
subtree.

-------------------------------------------------------
*/

class Solution {
    public List<Integer> inorderTraversal(TreeNode root) {
        List<Integer> res = new ArrayList<>();
        inorder(root, res);
        return res;
    }

    private void inorder(TreeNode node, List<Integer> res) {
        if (node == null)
            return;

        inorder(node.left, res);
        res.add(node.val);
        inorder(node.right, res);
    }
}