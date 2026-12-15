# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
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
"""

class Solution:
    def kthSmallest(self, root: Optional[TreeNode], k: int) -> int:
        st = []

        while root or st:
            while root:
                st.append(root)
                root = root.left

            root = st.pop()

            k -= 1

            if k == 0:
                return root.val

            root = root.right

        return -1