/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

/*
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
*/

class Solution {
    public List<Integer> rightSideView(TreeNode root) {
        List<Integer> ans = new ArrayList<>();

        if (root == null)
            return ans;

        Queue<TreeNode> q = new LinkedList<>();
        q.offer(root);

        while (!q.isEmpty()) {
            int size = q.size();

            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();

                if (i == size - 1)
                    ans.add(node.val);

                if (node.left != null)
                    q.offer(node.left);

                if (node.right != null)
                    q.offer(node.right);
            }
        }

        return ans;
    }
}