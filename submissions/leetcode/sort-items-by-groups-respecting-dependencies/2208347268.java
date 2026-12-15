class Solution {
    public int[] sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        List<Integer>[] itemGraph = new ArrayList[n];
        List<Integer>[] groupGraph = new ArrayList[m];

        for (int i = 0; i < n; i++)
            itemGraph[i] = new ArrayList<>();

        for (int i = 0; i < m; i++)
            groupGraph[i] = new ArrayList<>();

        int[] itemIndegree = new int[n];
        int[] groupIndegree = new int[m];

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems.get(i)) {
                itemGraph[prev].add(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].add(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        List<Integer> itemOrder = topoSort(itemGraph, itemIndegree);
        List<Integer> groupOrder = topoSort(groupGraph, groupIndegree);

        if (itemOrder.size() != n || groupOrder.size() != m)
            return new int[0];

        List<Integer>[] groupedItems = new ArrayList[m];

        for (int i = 0; i < m; i++)
            groupedItems[i] = new ArrayList<>();

        for (int item : itemOrder)
            groupedItems[group[item]].add(item);

        List<Integer> ans = new ArrayList<>();

        for (int g : groupOrder)
            ans.addAll(groupedItems[g]);

        return ans.stream().mapToInt(Integer::intValue).toArray();
    }

    private List<Integer> topoSort(List<Integer>[] graph, int[] indegree) {
        Queue<Integer> q = new LinkedList<>();
        List<Integer> order = new ArrayList<>();

        for (int i = 0; i < indegree.length; i++) {
            if (indegree[i] == 0)
                q.offer(i);
        }

        while (!q.isEmpty()) {
            int u = q.poll();
            order.add(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.offer(v);
            }
        }

        return order;
    }
}