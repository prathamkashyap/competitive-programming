# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 199. Binary Tree Right Side View

Approach : Breadth-First Search
Pattern  : Binary Tree, BFS, Level Order Traversal

Time      : O(n)
Aux Space : O(w)
Output    : O(h)

Key Insight:
Traverse the tree level by level using a queue.

At each level, process exactly the number of nodes
present at the start of that level. Add the last node
processed to the answer.

w = maximum width of the tree
h = height of the tree

-------------------------------------------------------
"""

from collections import deque

class Solution:
    def rightSideView(self, root: Optional[TreeNode]) -> list[int]:
        ans = []

        if root is None:
            return ans

        q = deque([root])

        while q:
            size = len(q)

            for i in range(size):
                node = q.popleft()

                if i == size - 1:
                    ans.append(node.val)

                if node.left:
                    q.append(node.left)

                if node.right:
                    q.append(node.right)

        return ans