/*
-------------------------------------------------------
Problem 3551. Minimum Swaps to Sort by Digit Sum

Approach : Sorting + Cycle Detection
Pattern  : Arrays, Hashing, Permutations

Time      : O(n log n) expected
Aux Space : O(n)

Key Insight:
Sort elements by (digit sum, value).

Map each value to its target sorted index.
Each permutation cycle of length k requires k - 1 swaps.

-------------------------------------------------------
*/

#include <vector>
#include <algorithm>
#include <unordered_map>
#include <utility>

using namespace std;

class Solution {
private:
    int digitSum(int x) {
        int sum = 0;

        while (x > 0) {
            sum += x % 10;
            x /= 10;
        }

        return sum;
    }

public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();

        vector<pair<pair<int, int>, int>> order;
        order.reserve(n);

        for (int x : nums) {
            order.push_back({{digitSum(x), x}, x});
        }

        sort(order.begin(), order.end());

        unordered_map<int, int> targetIndex;
        targetIndex.reserve(2 * n);

        for (int i = 0; i < n; i++) {
            targetIndex[order[i].second] = i;
        }

        vector<bool> visited(n, false);
        int swaps = 0;

        for (int i = 0; i < n; i++) {
            if (visited[i]) {
                continue;
            }

            int j = i;
            int cycleSize = 0;

            while (!visited[j]) {
                visited[j] = true;
                j = targetIndex[nums[j]];
                cycleSize++;
            }

            swaps += cycleSize - 1;
        }

        return swaps;
    }
};