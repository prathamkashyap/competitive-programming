/*
-------------------------------------------------------
Problem : 295. Find Median from Data Stream
Approach: Two Heaps
Pattern : Heap / Data Stream

addNum()    : O(log n)
findMedian(): O(1)
Aux Space   : O(n)

Key Insight:
Max-heap stores the smaller half.
Min-heap stores the larger half.
Keep the max-heap equal in size to the min-heap
or larger by exactly one element.
-------------------------------------------------------
*/

#include <queue>
#include <vector>

using namespace std;

class MedianFinder {
private:
    priority_queue<int> lower;  // Max-heap
    priority_queue<int, vector<int>, greater<int>> upper;  // Min-heap

public:
    MedianFinder() {
    }

    void addNum(int num) {
        if (lower.empty() || num <= lower.top()) {
            lower.push(num);
        } else {
            upper.push(num);
        }

        // Balance the heaps.
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        } else if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

    double findMedian() {
        if (lower.size() == upper.size()) {
            return (static_cast<double>(lower.top()) + upper.top()) / 2.0;
        }

        return lower.top();
    }
};

/*
Usage:
MedianFinder mf;
mf.addNum(1);
mf.addNum(2);
double median = mf.findMedian(); // 1.5
mf.addNum(3);
median = mf.findMedian();        // 2.0
*/