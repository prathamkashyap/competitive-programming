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
*/

class Solution {
    public List<List<Integer>> levelOrder(TreeNode root) {
        List<List<Integer>> ans = new ArrayList<>();

        if (root == null)
            return ans;

        Queue<TreeNode> q = new LinkedList<>();
        q.offer(root);

        while (!q.isEmpty()) {
            int size = q.size();
            List<Integer> level = new ArrayList<>();

            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();

                level.add(node.val);

                if (node.left != null)
                    q.offer(node.left);

                if (node.right != null)
                    q.offer(node.right);
            }

            ans.add(level);
        }

        return ans;
    }
}