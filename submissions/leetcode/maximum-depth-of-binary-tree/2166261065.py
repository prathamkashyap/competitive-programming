# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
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
"""

class Solution:
    def maxDepth(self, root: Optional[TreeNode]) -> int:
        if root is None:
            return 0

        return 1 + max(
            self.maxDepth(root.left),
            self.maxDepth(root.right)
        )