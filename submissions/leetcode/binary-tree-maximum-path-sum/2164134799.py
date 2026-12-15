# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 124. Binary Tree Maximum Path Sum

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Tree DP

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
For every node, compute the maximum downward path sum
that can be extended to its parent.

Negative path sums are discarded because they only
decrease the total.

The path passing through the current node can include
both left and right subtrees:

    node.val + left + right

But the value returned to the parent can use only one
side:

    node.val + max(left, right)

-------------------------------------------------------
"""

class Solution:
    def maxPathSum(self, root: Optional[TreeNode]) -> int:
        max_sum = float("-inf")

        def dfs(node: Optional[TreeNode]) -> int:
            nonlocal max_sum

            if node is None:
                return 0

            left = max(0, dfs(node.left))
            right = max(0, dfs(node.right))

            max_sum = max(max_sum, node.val + left + right)

            return node.val + max(left, right)

        dfs(root)

        return max_sum