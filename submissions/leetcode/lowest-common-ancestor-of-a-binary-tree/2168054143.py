# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, x):
#         self.val = x
#         self.left = None
#         self.right = None

"""
-------------------------------------------------------
Problem 236. Lowest Common Ancestor of a Binary Tree

Approach : Recursive DFS
Pattern  : Binary Tree, DFS, Divide and Conquer

Time      : O(n)
Aux Space : O(h)
Output    : O(1)

Key Insight:
If the current node is None or matches p or q,
return it.

Recursively search both subtrees:
- If both results are non-None, the current node is
  the LCA.
- Otherwise, propagate the non-None result upward.

-------------------------------------------------------
"""

class Solution:
    def lowestCommonAncestor(
        self,
        root: Optional[TreeNode],
        p: TreeNode,
        q: TreeNode
    ) -> Optional[TreeNode]:

        if root is None or root is p or root is q:
            return root

        left = self.lowestCommonAncestor(root.left, p, q)
        right = self.lowestCommonAncestor(root.right, p, q)

        if left is not None and right is not None:
            return root

        return left if left is not None else right