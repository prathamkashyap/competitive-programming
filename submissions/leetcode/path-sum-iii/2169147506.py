# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 437. Path Sum III

Approach : Prefix Sum + DFS
Pattern  : Binary Tree, Recursion, Hash Map

Time      : O(n) average
Aux Space : O(n)
Output    : O(1)

Key Insight:
Let prefix_sum be the sum from the root to the current
node.

A path ending at the current node has sum targetSum if
an earlier prefix sum equals:

    prefix_sum - targetSum

The hash map stores prefix sum frequencies along the
current root-to-node path.

Remove the current prefix sum while backtracking so
that paths from different branches are not mixed.

-------------------------------------------------------
"""

from collections import defaultdict

class Solution:
    def pathSum(self, root: Optional[TreeNode], targetSum: int) -> int:
        frequency = defaultdict(int)
        frequency[0] = 1

        def dfs(node: Optional[TreeNode], prefix_sum: int) -> int:
            if node is None:
                return 0

            prefix_sum += node.val

            paths = frequency[prefix_sum - targetSum]
            frequency[prefix_sum] += 1

            paths += dfs(node.left, prefix_sum)
            paths += dfs(node.right, prefix_sum)

            frequency[prefix_sum] -= 1

            return paths

        return dfs(root, 0)