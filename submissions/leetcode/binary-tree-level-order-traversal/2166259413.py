# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 102. Binary Tree Level Order Traversal

Approach : Breadth-First Search
Pattern  : Binary Tree, BFS, Level Order Traversal

Time      : O(n)
Aux Space : O(w)
Output    : O(n)

Key Insight:
Use a queue to process the tree level by level.

At the beginning of each level, store the current queue
size. Process exactly that many nodes, store their values
in one list, and enqueue their children for the next
level.

-------------------------------------------------------
"""

from collections import deque

class Solution:
    def levelOrder(self, root: Optional[TreeNode]) -> list[list[int]]:
        ans = []

        if root is None:
            return ans

        q = deque([root])

        while q:
            size = len(q)
            level = []

            for _ in range(size):
                node = q.popleft()

                level.append(node.val)

                if node.left:
                    q.append(node.left)

                if node.right:
                    q.append(node.right)

            ans.append(level)

        return ans