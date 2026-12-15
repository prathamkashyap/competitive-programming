"""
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
"""

from typing import List
from collections import deque

class Solution:
    def canFinish(
        self,
        numCourses: int,
        prerequisites: List[List[int]]
    ) -> bool:
        adj = [[] for _ in range(numCourses)]
        indegree = [0] * numCourses

        for course, prereq in prerequisites:
            adj[prereq].append(course)
            indegree[course] += 1

        q = deque(
            i for i in range(numCourses)
            if indegree[i] == 0
        )

        completed = 0

        while q:
            course = q.popleft()
            completed += 1

            for nxt in adj[course]:
                indegree[nxt] -= 1

                if indegree[nxt] == 0:
                    q.append(nxt)

        return completed == numCourses