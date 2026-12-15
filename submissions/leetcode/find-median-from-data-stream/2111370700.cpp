class MedianFinder {
public:
    priority_queue<int> left;
    priority_queue<int, vector<int>, greater<int>> right;

    MedianFinder() {}

    void addNum(int num) {
        if (left.empty() || num <= left.top())
            left.push(num);
        else
            right.push(num);

        // Keep left equal to or one larger than right.
        if (left.size() > right.size() + 1) {
            right.push(left.top());
            left.pop();
        }
        else if (right.size() > left.size()) {
            left.push(right.top());
            right.pop();
        }
    }

    double findMedian() {
        if (left.size() > right.size())
            return left.top();

        return (left.top() + right.top()) / 2.0;
    }
};

/*
-------------------------------------------------------
Problem 295. Find Median from Data Stream

Approach : Two Heaps
Pattern  : Heap, Data Stream

Time:
addNum()      : O(log n)
findMedian()  : O(1)

Aux Space     : O(n)

Key Insight:
Split the numbers into two halves. A max heap stores the
smaller half and a min heap stores the larger half. Keep
the heaps balanced so that the median is always at one or
both heap tops.
-------------------------------------------------------
*/