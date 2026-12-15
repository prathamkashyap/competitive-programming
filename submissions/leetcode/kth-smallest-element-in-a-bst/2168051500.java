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
Problem 230. Kth Smallest Element in a BST

Approach : Iterative Inorder Traversal
Pattern  : Binary Search Tree, DFS, Stack

Time      : O(h + k)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Inorder traversal of a BST visits nodes in ascending
order.

Use a stack to traverse the tree iteratively:
- Push nodes while moving left.
- Pop the next smallest node and decrement k.
- If k becomes 0, return the current node's value.
- Otherwise, continue into its right subtree.

Stop as soon as the kth node is found.

-------------------------------------------------------
*/

class Solution {
    public int kthSmallest(TreeNode root, int k) {
        Deque<TreeNode> st = new ArrayDeque<>();

        while (root != null || !st.isEmpty()) {
            while (root != null) {
                st.push(root);
                root = root.left;
            }

            root = st.pop();

            k--;

            if (k == 0)
                return root.val;

            root = root.right;
        }

        return -1;
    }
}