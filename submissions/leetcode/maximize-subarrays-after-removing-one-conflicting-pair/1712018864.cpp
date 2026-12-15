class Solution {
public:
    long long maxSubarrays(int n, vector<vector<int>>& conflictingPairs) {
       vector<int> firstMinBoundary(n + 1, INT_MAX);
        vector<int> secondMinBoundary(n + 1, INT_MAX);

        // Populate minimum boundaries for each 'a' in pairs (a < b)
        for (auto& p : conflictingPairs) {
            int left = min(p[0], p[1]);
            int right = max(p[0], p[1]);
            if (right < firstMinBoundary[left]) {
                secondMinBoundary[left] = firstMinBoundary[left];
                firstMinBoundary[left] = right;
            } else if (right < secondMinBoundary[left]) {
                secondMinBoundary[left] = right;
            }
        }

        long long totalCount = 0;
        int currentMinIndex = n;
        int overallSecondMin = INT_MAX;
        vector<long long> removalEffectCount(n + 1, 0);

        // Traverse from right to left counting valid subarrays and evaluating removal impact
        for (int i = n; i >= 1; --i) {
            if (firstMinBoundary[currentMinIndex] > firstMinBoundary[i]) {
                overallSecondMin = min(overallSecondMin, firstMinBoundary[currentMinIndex]);
                currentMinIndex = i;
            } else {
                overallSecondMin = min(overallSecondMin, firstMinBoundary[i]);
            }

            // Add count of subarrays without conflict boundaries beyond current index
            totalCount += min(firstMinBoundary[currentMinIndex], n + 1) - i;

            // Calculate potential increment if we remove conflict related to currentMinIndex
            removalEffectCount[currentMinIndex] +=
                min(min(overallSecondMin, secondMinBoundary[currentMinIndex]), n + 1) -
                min(firstMinBoundary[currentMinIndex], n + 1);
        }

        // Return total subarrays after removing optimal conflicting pair
        return totalCount + *max_element(removalEffectCount.begin(), removalEffectCount.end());
    }
};

