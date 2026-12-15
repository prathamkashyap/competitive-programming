class Solution {
public:
    int find(int x, vector<int>& parent) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x], parent);
    }

    void unite(int a, int b, vector<int>& parent, vector<int>& size) {
        a = find(a, parent);
        b = find(b, parent);

        if (a == b)
            return;

        if (size[a] < size[b])
            swap(a, b);

        parent[b] = a;
        size[a] += size[b];
    }

    int minEdgesReq(int n, vector<vector<int>>& edges) {
        int m = edges.size();

        if (m < n - 1)
            return -1;

        vector<int> parent(n);
        vector<int> size(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (auto &e : edges)
            unite(e[0], e[1], parent, size);

        int components = 0;

        for (int i = 0; i < n; i++) {
            if (find(i, parent) == i)
                components++;
        }

        return components - 1;
    }
};