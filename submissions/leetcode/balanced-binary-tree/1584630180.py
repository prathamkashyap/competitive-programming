# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def isBalanced(self, root: Optional[TreeNode]) -> bool:
        # Helper function that returns (is_balanced, height)
        def check_balance(node):
            # Base case: empty tree is balanced with height -1
            if not node:
                return True, -1
            
            # Check if left subtree is balanced and get its height
            left_balanced, left_height = check_balance(node.left)
            if not left_balanced:
                return False, 0  # Short-circuit if left subtree is unbalanced
            
            # Check if right subtree is balanced and get its height
            right_balanced, right_height = check_balance(node.right)
            if not right_balanced:
                return False, 0  # Short-circuit if right subtree is unbalanced
            
            # Check if current node is balanced (height difference <= 1)
            is_balanced = abs(left_height - right_height) <= 1
            
            # Current node's height is 1 + max height of its subtrees
            height = 1 + max(left_height, right_height)
            
            return is_balanced, height
        
        # The tree is balanced if the helper function returns True
        balanced, _ = check_balance(root)
        return balanced