class Solution {
public:
    bool stoneGameIX(vector<int>& stones) {
        int cnt[3] = {};

        for (int x : stones)
            cnt[x % 3]++;

        if (cnt[0] % 2 == 0)
            return cnt[1] > 0 && cnt[2] > 0;

        return abs(cnt[1] - cnt[2]) > 2;
    }
};

/*
-------------------------------------------------------
Problem 2029. Stone Game IX

Approach : Game Theory + Modular Arithmetic
Pattern  : Game Theory, Greedy, Modulo

Time      : O(n)
Aux Space : O(1)

Key Insight:
Only x % 3 matters because Alice loses whenever the
running sum becomes divisible by 3. Therefore, reduce
all stones into three groups based on their remainder:
0, 1, and 2. The winning condition can then be determined
from the counts of these three groups.

-------------------------------------------------------
*/