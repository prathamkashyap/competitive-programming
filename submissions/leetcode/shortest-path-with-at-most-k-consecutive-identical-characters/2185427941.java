/*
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
*/

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.PriorityQueue;

class Solution {
    public int shortestPath(
        int n,
        int[][] edges,
        String labels,
        int k
    ) {

        List<int[]>[] adj = new ArrayList[n];

        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }

        for (int[] edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];

            adj[u].add(new int[]{v, w});
        }

        long INF = Long.MAX_VALUE / 4;

        long[][] dist = new long[n][k + 1];

        for (int i = 0; i < n; i++) {
            Arrays.fill(dist[i], INF);
        }

        PriorityQueue<long[]> pq = new PriorityQueue<>(
            (a, b) -> Long.compare(a[0], b[0])
        );

        dist[0][1] = 0;
        pq.offer(new long[]{0, 0, 1});

        while (!pq.isEmpty()) {
            long[] current = pq.poll();

            long cost = current[0];
            int u = (int) current[1];
            int count = (int) current[2];

            if (cost != dist[u][count]) {
                continue;
            }

            if (u == n - 1) {
                return (int) cost;
            }

            for (int[] edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];

                int nextCount = (labels.charAt(u) == labels.charAt(v))
                    ? count + 1
                    : 1;

                if (nextCount > k) {
                    continue;
                }

                long newCost = cost + w;

                if (newCost < dist[v][nextCount]) {
                    dist[v][nextCount] = newCost;

                    pq.offer(new long[]{
                        newCost, v, nextCount
                    });
                }
            }
        }

        return -1;
    }
}