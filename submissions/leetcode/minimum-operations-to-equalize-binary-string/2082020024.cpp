/*

-------------------------------------------------------
Problem 3666. Minimum Operations to Equalize Binary String

Approach : BFS + Ordered Set
Pattern  : Graph, BFS, Math

Time      : O(n log n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
The exact positions of the bits are irrelevant. The only
state that matters is the current number of zeros.

If the current state has cur zeros, then after flipping
exactly k bits the next state is:

    next = cur + k - 2x

where x is the number of zeros chosen to flip.

Perform BFS over the possible zero-count states while
using ordered sets to efficiently enumerate all reachable
states within the valid range.

-------------------------------------------------------

*/

class Solution {
public:
    int minOperations(string s, int k) {
        int n = s.size();

        vector<set<int>> states(2);

        for (int i = 0; i <= n; i++) {
            states[i % 2].insert(i);
        } 

        int zeros = 0;

        for (char c : s) {
            if (c == '0')
                zeros++;
        }

        queue<int> q;
        q.push(zeros);

        states[zeros % 2].erase(zeros);

        int steps = 0;

        while (!q.empty()) {
            int sz = q.size();

            while (sz--) {
                int cur = q.front();
                q.pop();

                if (cur == 0)
                    return steps;

                int L = cur + k - 2 * min(cur, k);
                int R = cur + k - 2 * max(0, k - (n - cur));

                auto& st = states[L % 2];

                auto it = st.lower_bound(L);

                while (it != st.end() && *it <= R) {
                    int nxt = *it;
                    q.push(nxt);
                    it = st.erase(it);
                }
            }

            steps++;
        }

        return -1;
    }
};