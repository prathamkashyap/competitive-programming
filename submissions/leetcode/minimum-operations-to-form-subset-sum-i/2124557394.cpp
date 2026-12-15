/*
-------------------------------------------------------
Problem. Minimum Operations to Form Subset Sum I

Approach : Greedy State Generation + 0/1 DP
Pattern  : Subset Sum / Minimum-Cost DP

Time      : O(n * sum * log(sum))
Aux Space : O(sum)

Key Insight:
For each number x, every useful reachable value is obtained
either by repeatedly doubling x or repeatedly halving x.

For every reachable value <= sum, store the number of
operations needed to obtain it. Then use 0/1 knapsack DP:

    dp[s] = minimum operations needed to form sum s

Each original element can be used at most once.

-------------------------------------------------------
*/

class Solution {
public:
    int minOperations(vector<int>& nums, int sum) {
        const int INF = 1e9;

        vector<int> merviqunax = nums;

        vector<int> dp(sum + 1, INF);
        dp[0] = 0;

        for (int x : merviqunax) {
            vector<pair<int, int>> states;

            long long value = x;
            int cost = 0;

            while (value <= sum) {
                states.push_back({(int)value, cost});

                if (value > sum / 2)
                    break;

                value *= 2;
                cost++;
            }

            value = x;
            cost = 0;

            while (value > 0) {
                value /= 2;
                cost++;

                if (value == 0)
                    break;

                if (value <= sum)
                    states.push_back({(int)value, cost});
            }

            vector<int> next = dp;

            for (int current = 0; current <= sum; current++) {
                if (dp[current] == INF)
                    continue;

                for (auto [value, operations] : states) {
                    if (current + value <= sum) {
                        next[current + value] =
                            min(next[current + value],
                                dp[current] + operations);
                    }
                }
            }

            dp.swap(next);
        }

        return dp[sum] == INF ? -1 : dp[sum];
    }
};