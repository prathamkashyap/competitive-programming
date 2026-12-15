/*
-------------------------------------------------------
Problem 933. Number of Recent Calls

Approach : Queue Simulation
Pattern  : Design / Queue / Sliding Window

Time      : O(1) Amortized per ping
Aux Space : O(n)
Output    : O(1)

Key Insight:
Store timestamps in increasing order. When a new request
arrives at time t, remove every timestamp smaller than
t - 3000.

Because timestamps are strictly increasing, a removed
timestamp can never become valid again.

-------------------------------------------------------
*/

class RecentCounter {
public:
    queue<int> q;

    RecentCounter() {
    }

    int ping(int t) {
        q.push(t);

        while (q.front() < t - 3000)
            q.pop();

        return q.size();
    }
};

/**
 * Your RecentCounter object will be instantiated and called as such:
 * RecentCounter* obj = new RecentCounter();
 * int param_1 = obj->ping(t);
 */