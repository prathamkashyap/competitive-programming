class Solution {
public:
    int countEdges(vector<vector<int>>& adj) {
        long long edges = 0;

        for (const auto& neighbors : adj) {
            edges += neighbors.size();
        }

        return edges / 2;
    }
};