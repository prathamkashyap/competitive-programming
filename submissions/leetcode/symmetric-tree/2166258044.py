# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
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
"""

class Solution:
    def isSymmetric(self, root: Optional[TreeNode]) -> bool:
        def is_mirror(left: Optional[TreeNode],
                      right: Optional[TreeNode]) -> bool:
            if left is None and right is None:
                return True

            if left is None or right is None:
                return False

            return (
                left.val == right.val
                and is_mirror(left.left, right.right)
                and is_mirror(left.right, right.left)
            )

        if root is None:
            return True

        return is_mirror(root.left, root.right)