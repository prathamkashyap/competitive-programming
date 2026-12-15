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
Problem 108. Convert Sorted Array to Binary Search Tree

Approach : Divide and Conquer + Recursion
Pattern  : Binary Tree, BST, Recursion

Time      : O(n)
Aux Space : O(log n)
Output    : O(n)

Key Insight:
Choose the middle element of the sorted array as the
root. Recursively use the left half to construct the
left subtree and the right half to construct the right
subtree. This produces a height-balanced BST.

-------------------------------------------------------
*/

class Solution {
    public TreeNode sortedArrayToBST(int[] nums) {
        return build(nums, 0, nums.length - 1);
    }

    private TreeNode build(int[] nums, int left, int right) {
        if (left > right)
            return null;

        int mid = left + (right - left) / 2;

        TreeNode root = new TreeNode(nums[mid]);

        root.left = build(nums, left, mid - 1);
        root.right = build(nums, mid + 1, right);

        return root;
    }
}