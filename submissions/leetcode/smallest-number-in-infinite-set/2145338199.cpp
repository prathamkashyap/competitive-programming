/*
-------------------------------------------------------
Problem 2336. Smallest Number in Infinite Set

Approach : Min-Heap + Hash Set
Pattern  : Design, Heap, Hash Table

Time      : O(log n) per popSmallest
            O(log n) per addBack
Aux Space : O(n)
Output    : O(1)

Key Insight:
We do not need to store the infinite set.

'next' represents the smallest number that has never
been removed.

The min-heap stores numbers that were removed and then
added back. The hash set prevents duplicate entries.

If the heap is non-empty, its minimum is the smallest
available number. Otherwise, return 'next'.

-------------------------------------------------------
*/

class SmallestInfiniteSet {
public:
    priority_queue<int, vector<int>, greater<int>> pq;
    unordered_set<int> used;
    int next = 1;

    SmallestInfiniteSet() {
    }

    int popSmallest() {
        if (!pq.empty()) {
            int smallest = pq.top();
            pq.pop();
            used.erase(smallest);
            return smallest;
        }

        return next++;
    }

    void addBack(int num) {
        if (num >= next || used.count(num))
            return;

        pq.push(num);
        used.insert(num);
    }
};