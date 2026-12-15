class Solution {
public:
    int minComputation(vector<int>& files) {
        priority_queue<int, vector<int>, greater<int>> pq;

        for (int file : files)
            pq.push(file);

        int totalCost = 0;

        while (pq.size() > 1) {
            int a = pq.top();
            pq.pop();

            int b = pq.top();
            pq.pop();

            int merged = a + b;
            totalCost += merged;

            pq.push(merged);
        }

        return totalCost;
    }
};