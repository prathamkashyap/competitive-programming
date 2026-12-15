/*
-------------------------------------------------------
Problem. Minimum Operations to Form Subset Sum II

Approach : Reachable States + Minimum-Cost 0/1 DP
Pattern  : Dynamic Programming / Bit Manipulation

Time      : O(n * sum * log²(max(nums[i])))
Aux Space : O(sum + log²(max(nums[i])))

Key Insight:
For one value x, any useful sequence of operations can
be reduced to some number of divisions followed by some
number of multiplications.

Therefore every reachable value has the form:

    floor(x / 2^d) * 2^m

with cost:

    d + m

Enumerate all reachable values <= sum and keep their
minimum costs. Then use 0/1 DP where dp[j] is the minimum
number of operations needed to form sum j.

-------------------------------------------------------
*/

class Solution {
public:
    int minOperations(vector<int>& nums, int sum) {
        const int INF = 1e9;

        vector<int> zoltravepi = nums;

        vector<int> dp(sum + 1, INF);
        dp[0] = 0;

        for (int x : zoltravepi) {
            unordered_map<int, int> best;

            long long divided = x;
            int divideCost = 0;

            while (divided > 0) {
                long long value = divided;
                int multiplyCost = 0;

                while (value <= sum) {
                    int v = (int)value;
                    int cost = divideCost + multiplyCost;

                    if (!best.count(v))
                        best[v] = cost;
                    else
                        best[v] = min(best[v], cost);

                    if (value > sum / 2)
                        break;

                    value *= 2;
                    multiplyCost++;
                }

                divided /= 2;
                divideCost++;
            }

            vector<int> next = dp;

            for (auto [value, cost] : best) {
                for (int current = 0; current + value <= sum; current++) {
                    if (dp[current] == INF)
                        continue;

                    next[current + value] = min(
                        next[current + value],
                        dp[current] + cost
                    );
                }
            }

            dp.swap(next);
        }

        return dp[sum] == INF ? -1 : dp[sum];
    }
};