#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long, vector<long>, greater<>> minHeap(nums.begin(), nums.end());
        int operations = 0;

        while (minHeap.size() > 1 && minHeap.top() < k) {
            long x = minHeap.top(); minHeap.pop();
            long y = minHeap.top(); minHeap.pop();
            minHeap.push(2 * std::min(x, y) + std::max(x, y));
            ++operations;
        }

        return operations;
    }
};
