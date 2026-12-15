# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

"""
-------------------------------------------------------
Problem 98. Validate Binary Search Tree

Approach : Recursive DFS with Bounds
Pattern  : Binary Search Tree, DFS

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
Every node must lie within a valid range determined by
its ancestors.

For the left subtree:
    upper bound = current node value

For the right subtree:
    lower bound = current node value

Use strict inequalities because duplicate values are
not allowed in a BST.

-------------------------------------------------------
"""

class Solution:
    def isValidBST(self, root: Optional[TreeNode]) -> bool:

        def check(node: Optional[TreeNode],
                  low: float,
                  high: float) -> bool:

            if node is None:
                return True

            if node.val <= low or node.val >= high:
                return False

            return (
                check(node.left, low, node.val) and
                check(node.right, node.val, high)
            )

        return check(root, float("-inf"), float("inf"))