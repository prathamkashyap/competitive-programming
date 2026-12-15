# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

"""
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
"""

class Solution:
    def inorderTraversal(self, root: Optional[TreeNode]) -> list[int]:
        res = []

        def inorder(node: Optional[TreeNode]) -> None:
            if node is None:
                return

            inorder(node.left)
            res.append(node.val)
            inorder(node.right)

        inorder(root)

        return res