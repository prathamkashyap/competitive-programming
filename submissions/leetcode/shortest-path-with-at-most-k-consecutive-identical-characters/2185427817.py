"""
-------------------------------------------------------
Problem : 3970. Shortest Path With At Most K Consecutive
          Identical Characters
Approach: Dijkstra + State Expansion
Pattern : Graph / Shortest Path / Priority Queue

Time      : O((n + m) * k * log(n * k))
Aux Space : O(n * k + m * k)

Key Insight:
The state consists of (node, consecutiveCount).
Different consecutive counts at the same node must
be maintained separately because they allow different
future transitions.
-------------------------------------------------------
"""

from typing import List
import heapq


class Solution:
    def shortestPath(
        self,
        n: int,
        edges: List[List[int]],
        labels: str,
        k: int
    ) -> int:

        adj = [[] for _ in range(n)]

        for u, v, w in edges:
            adj[u].append((v, w))

        INF = float('inf')

        dist = [[INF] * (k + 1) for _ in range(n)]

        dist[0][1] = 0

        pq = [(0, 0, 1)]

        while pq:
            cost, u, count = heapq.heappop(pq)

            if cost != dist[u][count]:
                continue

            if u == n - 1:
                return cost

            for v, w in adj[u]:
                next_count = (
                    count + 1 if labels[u] == labels[v] else 1
                )

                if next_count > k:
                    continue

                new_cost = cost + w

                if new_cost < dist[v][next_count]:
                    dist[v][next_count] = new_cost

                    heapq.heappush(
                        pq,
                        (new_cost, v, next_count)
                    )

        return -1