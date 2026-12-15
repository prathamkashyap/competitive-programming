# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 114. Flatten Binary Tree to Linked List

Approach : Morris-Style Traversal
Pattern  : Binary Tree, Pointer Manipulation

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
For each node with a left subtree, locate the
rightmost node of that left subtree.

Connect its right pointer to the current node's
original right subtree, move the left subtree to the
right, and set the left pointer to None.

Continue along the right pointers to produce the
preorder traversal in place.

-------------------------------------------------------
"""

class Solution:
    def flatten(self, root: Optional[TreeNode]) -> None:
        curr = root

        while curr:
            if curr.left:
                prev = curr.left

                while prev.right:
                    prev = prev.right

                prev.right = curr.right
                curr.right = curr.left
                curr.left = None

            curr = curr.right