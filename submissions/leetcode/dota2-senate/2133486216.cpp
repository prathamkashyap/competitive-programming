/*
-------------------------------------------------------
Problem 649. Dota2 Senate

Approach : Greedy + Queue
Pattern  : String / Queue / Simulation

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Store the indices of both parties separately.

The smaller front index acts first and bans the opposing
senator. The surviving senator returns in the next round
with index + n.

Continue until one party's queue becomes empty.

-------------------------------------------------------
*/

class Solution {
public:
    string predictPartyVictory(string senate) {
        int n = senate.size();

        queue<int> radiant;
        queue<int> dire;

        for (int i = 0; i < n; i++) {
            if (senate[i] == 'R')
                radiant.push(i);
            else
                dire.push(i);
        }

        while (!radiant.empty() && !dire.empty()) {
            int r = radiant.front();
            int d = dire.front();

            radiant.pop();
            dire.pop();

            if (r < d)
                radiant.push(r + n);
            else
                dire.push(d + n);
        }

        return radiant.empty() ? "Dire" : "Radiant";
    }
};