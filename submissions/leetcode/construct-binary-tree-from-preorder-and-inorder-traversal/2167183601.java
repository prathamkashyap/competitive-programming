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
Problem 105. Construct Binary Tree from Preorder and
Inorder Traversal

Approach : Recursive DFS + Hash Map
Pattern  : Binary Tree, Recursion, Divide and Conquer

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Preorder gives the root before its children.
Inorder separates the left and right subtrees.

Store each value's index in inorder using a hash map.
Use a shared preorder pointer to select the next root.

Build the left subtree before the right subtree.

-------------------------------------------------------
*/

class Solution {
    private int preIndex;
    private Map<Integer, Integer> inorderIndex;

    public TreeNode buildTree(int[] preorder, int[] inorder) {
        preIndex = 0;
        inorderIndex = new HashMap<>();

        for (int i = 0; i < inorder.length; i++) {
            inorderIndex.put(inorder[i], i);
        }

        return build(preorder, 0, inorder.length - 1);
    }

    private TreeNode build(int[] preorder, int left, int right) {
        if (left > right)
            return null;

        int rootVal = preorder[preIndex++];
        TreeNode root = new TreeNode(rootVal);

        int mid = inorderIndex.get(rootVal);

        root.left = build(preorder, left, mid - 1);
        root.right = build(preorder, mid + 1, right);

        return root;
    }
}