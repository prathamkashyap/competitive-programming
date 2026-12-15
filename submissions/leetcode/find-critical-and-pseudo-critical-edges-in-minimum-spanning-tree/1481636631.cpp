// class Solution {
// public:
//     vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        
//     }
// };
class Solution {
public:
    // Union-Find Data Structure
    class UnionFind {
    public:
        vector<int> parent, rank;
        
        UnionFind(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            for (int i = 0; i < n; i++) 
                parent[i] = i;
        }
        
        int find(int x) {
            if (parent[x] != x) 
                parent[x] = find(parent[x]);
            return parent[x];
        }
        
        bool unite(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return false;
            
            if (rank[px] < rank[py]) 
                swap(px, py);
            parent[py] = px;
            
            if (rank[px] == rank[py]) 
                rank[px]++;
            
            return true;
        }
    };
    
    // Calculate MST weight
    int getMSTWeight(int n, vector<vector<int>>& edges, int excludeEdge, int forceEdge) {
        UnionFind uf(n);
        int mstWeight = 0;
        int edgesUsed = 0;
        
        // Force an edge if specified
        if (forceEdge != -1) {
            uf.unite(edges[forceEdge][0], edges[forceEdge][1]);
            mstWeight += edges[forceEdge][2];
            edgesUsed++;
        }
        
        // Sort edges by weight
        vector<pair<int, int>> sortedEdges;
        for (int i = 0; i < edges.size(); i++) {
            if (i != excludeEdge) 
                sortedEdges.push_back({edges[i][2], i});
        }
        sort(sortedEdges.begin(), sortedEdges.end());
        
        // Kruskal's algorithm
        for (auto& [weight, index] : sortedEdges) {
            int u = edges[index][0], v = edges[index][1];
            if (uf.unite(u, v)) {
                mstWeight += weight;
                edgesUsed++;
            }
        }
        
        // Check if MST is valid
        return (edgesUsed == n - 1) ? mstWeight : INT_MAX;
    }
    
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        // Add original index to edges
        for (int i = 0; i < edges.size(); i++) 
            edges[i].push_back(i);
        
        // Sort edges by weight
        sort(edges.begin(), edges.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[2] < b[2];
        });
        
        // Calculate original MST weight
        int originalMSTWeight = getMSTWeight(n, edges, -1, -1);
        
        vector<int> criticalEdges, pseudoCriticalEdges;
        
        // Check each edge
        for (int i = 0; i < edges.size(); i++) {
            // Check if edge is critical
            int weightWithoutEdge = getMSTWeight(n, edges, i, -1);
            if (weightWithoutEdge > originalMSTWeight) {
                criticalEdges.push_back(edges[i][3]);
                continue;
            }
            
            // Check if edge is pseudo-critical
            int weightWithEdge = getMSTWeight(n, edges, -1, i);
            if (weightWithEdge == originalMSTWeight) {
                pseudoCriticalEdges.push_back(edges[i][3]);
            }
        }
        
        return {criticalEdges, pseudoCriticalEdges};
    }
};
