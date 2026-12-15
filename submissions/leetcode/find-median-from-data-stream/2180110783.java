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

import java.util.Collections;
import java.util.PriorityQueue;

class MedianFinder {
    private PriorityQueue<Integer> lower; // Max-heap
    private PriorityQueue<Integer> upper; // Min-heap

    public MedianFinder() {
        lower = new PriorityQueue<>(Collections.reverseOrder());
        upper = new PriorityQueue<>();
    }

    public void addNum(int num) {
        if (lower.isEmpty() || num <= lower.peek()) {
            lower.offer(num);
        } else {
            upper.offer(num);
        }

        // Balance the heaps.
        if (lower.size() > upper.size() + 1) {
            upper.offer(lower.poll());
        } else if (upper.size() > lower.size()) {
            lower.offer(upper.poll());
        }
    }

    public double findMedian() {
        if (lower.size() == upper.size()) {
            return ((double) lower.peek() + upper.peek()) / 2.0;
        }

        return lower.peek();
    }
}

/*
Usage:
MedianFinder mf = new MedianFinder();
mf.addNum(1);
mf.addNum(2);
double median = mf.findMedian(); // 1.5
mf.addNum(3);
median = mf.findMedian();        // 2.0
*/