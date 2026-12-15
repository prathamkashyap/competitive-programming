class Solution {
public:
    bool canProduce(long long mid, vector<int>& composition, vector<int>& stock, vector<int>& cost, int budget) {
        long long totalCost = 0;
        int n = composition.size();

        for (int i = 0; i < n; i++) {
            long long required = (long long)composition[i] * mid;
            long long needed = max(0LL, required - stock[i]);
            totalCost += needed * cost[i];

            if (totalCost > budget) return false;
        }
        return totalCost <= budget;
    }

    int maxNumberOfAlloys(int n, int k, int budget, vector<vector<int>>& composition, vector<int>& stock, vector<int>& cost) {
        int maxAlloys = 0;

        for (int i = 0; i < k; i++) {
            int left = 0, right = 1e9, best = 0;
            
            while (left <= right) {
                long long mid = left + (right - left) / 2;
                
                if (canProduce(mid, composition[i], stock, cost, budget)) {
                    best = mid;
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }

            maxAlloys = max(maxAlloys, best);
        }

        return maxAlloys;
    }
};
