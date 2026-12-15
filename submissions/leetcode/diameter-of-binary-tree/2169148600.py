# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 543. Diameter of Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, Tree DP

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
The longest path passing through a node has length:

    left_height + right_height

Update the global diameter using this sum.

Return the height to the parent:

    1 + max(left_height, right_height)

The diameter is measured in edges, not nodes.

-------------------------------------------------------
"""

class Solution:
    def diameterOfBinaryTree(self, root: Optional[TreeNode]) -> int:
        self.diameter = 0

        def height(node: Optional[TreeNode]) -> int:
            if node is None:
                return 0

            left = height(node.left)
            right = height(node.right)

            self.diameter = max(self.diameter, left + right)

            return 1 + max(left, right)

        height(root)
        return self.diameter