/*
-------------------------------------------------------
Problem 207. Course Schedule

Approach : Topological Sort (Kahn's Algorithm)
Pattern  : Graph, BFS, Cycle Detection

Time      : O(V + E)
Aux Space : O(V + E)

Key Insight:
A course can be completed when its indegree becomes 0.

If all courses are processed, the graph is acyclic.
Otherwise, a cycle prevents completion of all courses.

-------------------------------------------------------
*/

import java.util.ArrayList;
import java.util.LinkedList;
import java.util.List;
import java.util.Queue;

class Solution {
    public boolean canFinish(int numCourses, int[][] prerequisites) {
        List<List<Integer>> adj = new ArrayList<>();

        for (int i = 0; i < numCourses; i++) {
            adj.add(new ArrayList<>());
        }

        int[] indegree = new int[numCourses];

        for (int[] p : prerequisites) {
            int course = p[0];
            int prereq = p[1];

            adj.get(prereq).add(course);
            indegree[course]++;
        }

        Queue<Integer> q = new LinkedList<>();

        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0) {
                q.offer(i);
            }
        }

        int completed = 0;

        while (!q.isEmpty()) {
            int course = q.poll();
            completed++;

            for (int next : adj.get(course)) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.offer(next);
                }
            }
        }

        return completed == numCourses;
    }
}