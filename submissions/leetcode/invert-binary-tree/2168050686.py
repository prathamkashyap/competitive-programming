# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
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
"""

class Solution:
    def invertTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if root is None:
            return None

        root.left, root.right = root.right, root.left

        self.invertTree(root.left)
        self.invertTree(root.right)

        return root