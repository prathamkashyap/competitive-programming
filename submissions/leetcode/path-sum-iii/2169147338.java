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
Problem 437. Path Sum III

Approach : Prefix Sum + DFS
Pattern  : Binary Tree, Recursion, Hash Map

Time      : O(n) average
Aux Space : O(n)
Output    : O(1)

Key Insight:
Let prefixSum be the sum from the root to the current
node.

A path ending at the current node has sum targetSum if
an earlier prefix sum equals:

    prefixSum - targetSum

The hash map stores prefix sum frequencies along the
current root-to-node path.

Remove the current prefix sum while backtracking so
that paths from different branches are not mixed.

-------------------------------------------------------
*/

class Solution {
    private int dfs(TreeNode root,
                    long prefixSum,
                    int targetSum,
                    Map<Long, Integer> frequency) {
        if (root == null)
            return 0;

        prefixSum += root.val;

        int paths = frequency.getOrDefault(
            prefixSum - targetSum, 0
        );

        frequency.put(
            prefixSum,
            frequency.getOrDefault(prefixSum, 0) + 1
        );

        paths += dfs(root.left, prefixSum, targetSum, frequency);
        paths += dfs(root.right, prefixSum, targetSum, frequency);

        frequency.put(prefixSum, frequency.get(prefixSum) - 1);

        return paths;
    }

    public int pathSum(TreeNode root, int targetSum) {
        Map<Long, Integer> frequency = new HashMap<>();
        frequency.put(0L, 1);

        return dfs(root, 0L, targetSum, frequency);
    }
}