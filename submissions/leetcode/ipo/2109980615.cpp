/*
## Complexity Analysis

**Time Complexity:** `O(n log n + k log n)`
- Sorting the projects takes `O(n log n)`.
- Each project is inserted into the max heap at most once: `O(n log n)`.
- At most `k` heap removals are performed: `O(k log n)`.

**Space Complexity:** `O(n)`
- The sorted project list and the max heap together require `O(n)` space.
*/

class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        vector<pair<int,int>> projects;

        for (int i = 0; i < profits.size(); i++)
            projects.push_back({capital[i], profits[i]});

        sort(projects.begin(), projects.end());

        priority_queue<int> pq;

        int i = 0;
        int n = projects.size();

        while (k--) {

            while (i < n && projects[i].first <= w) {
                pq.push(projects[i].second);
                i++;
            }

            if (pq.empty())
                break;

            w += pq.top();
            pq.pop();
        }

        return w;
    }
};