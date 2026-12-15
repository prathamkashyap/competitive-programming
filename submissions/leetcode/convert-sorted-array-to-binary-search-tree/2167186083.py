# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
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
"""

class Solution:
    def sortedArrayToBST(self, nums: list[int]) -> Optional[TreeNode]:
        def build(left: int, right: int) -> Optional[TreeNode]:
            if left > right:
                return None

            mid = left + (right - left) // 2

            root = TreeNode(nums[mid])

            root.left = build(left, mid - 1)
            root.right = build(mid + 1, right)

            return root

        return build(0, len(nums) - 1)