# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
"""
-------------------------------------------------------
Problem 105. Construct Binary Tree from Preorder and
Inorder Traversal

Approach : Recursive DFS + Hash Map
Pattern  : Binary Tree, Recursion, Divide and Conquer

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Preorder gives the root before its children.
Inorder separates the left and right subtrees.

Store each value's index in inorder using a hash map.
Use a shared preorder pointer to select the next root.

Build the left subtree before the right subtree.

-------------------------------------------------------
"""

class Solution:
    def buildTree(self, preorder: List[int], inorder: List[int]) -> Optional[TreeNode]:
        inorder_index = {
            value: index for index, value in enumerate(inorder)
        }

        pre_index = 0

        def build(left: int, right: int) -> Optional[TreeNode]:
            nonlocal pre_index

            if left > right:
                return None

            root_val = preorder[pre_index]
            pre_index += 1

            root = TreeNode(root_val)
            mid = inorder_index[root_val]

            root.left = build(left, mid - 1)
            root.right = build(mid + 1, right)

            return root

        return build(0, len(inorder) - 1)