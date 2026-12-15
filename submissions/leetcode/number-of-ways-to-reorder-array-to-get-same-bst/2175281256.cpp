/*
-------------------------------------------------------
Problem 1569. Number of Ways to Reorder Array to Get Same BST

Approach : Combinatorics + Divide and Conquer
Pattern  : BST, Recursion, Pascal's Triangle

Time      : O(n^2)
Aux Space : O(n^2)

Key Insight:
Partition elements by value relative to the root.
Interleave the left and right subtree sequences in
C(n - 1, leftSize) ways.

Subtract 1 to exclude the original ordering.

-------------------------------------------------------
*/

#include <vector>

using namespace std;

class Solution {
private:
    static constexpr long long MOD = 1000000007LL;
    vector<vector<long long>> choose;

    long long dfs(const vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) {
            return 1;
        }

        vector<int> left, right;

        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[0]) {
                left.push_back(nums[i]);
            } else {
                right.push_back(nums[i]);
            }
        }

        long long ways = choose[n - 1][left.size()];

        ways = ways * dfs(left) % MOD;
        ways = ways * dfs(right) % MOD;

        return ways;
    }

public:
    int numOfWays(vector<int>& nums) {
        int n = nums.size();

        choose.assign(n + 1, vector<long long>(n + 1, 0));

        for (int i = 0; i <= n; i++) {
            choose[i][0] = choose[i][i] = 1;

            for (int j = 1; j < i; j++) {
                choose[i][j] =
                    (choose[i - 1][j - 1] + choose[i - 1][j]) % MOD;
            }
        }

        return (dfs(nums) - 1 + MOD) % MOD;
    }
};