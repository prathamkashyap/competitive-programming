from collections import deque

class Solution:
    def sortItems(self, n, m, group, beforeItems):
        for i in range(n):
            if group[i] == -1:
                group[i] = m
                m += 1

        itemGraph = [[] for _ in range(n)]
        groupGraph = [[] for _ in range(m)]

        itemIndegree = [0] * n
        groupIndegree = [0] * m

        for i in range(n):
            for prev in beforeItems[i]:
                itemGraph[prev].append(i)
                itemIndegree[i] += 1

                if group[prev] != group[i]:
                    groupGraph[group[prev]].append(group[i])
                    groupIndegree[group[i]] += 1

        def topoSort(graph, indegree):
            q = deque(i for i in range(len(indegree)) if indegree[i] == 0)
            order = []

            while q:
                u = q.popleft()
                order.append(u)

                for v in graph[u]:
                    indegree[v] -= 1

                    if indegree[v] == 0:
                        q.append(v)

            return order

        itemOrder = topoSort(itemGraph, itemIndegree)
        groupOrder = topoSort(groupGraph, groupIndegree)

        if len(itemOrder) != n or len(groupOrder) != m:
            return []

        groupedItems = [[] for _ in range(m)]

        for item in itemOrder:
            groupedItems[group[item]].append(item)

        ans = []

        for g in groupOrder:
            ans.extend(groupedItems[g])

        return ans