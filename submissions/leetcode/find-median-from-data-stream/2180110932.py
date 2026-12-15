"""
-------------------------------------------------------
Problem : 295. Find Median from Data Stream
Approach: Two Heaps
Pattern : Heap / Data Stream

addNum()    : O(log n)
findMedian(): O(1)
Aux Space   : O(n)

Key Insight:
Max-heap stores the smaller half using negative values.
Min-heap stores the larger half.
Keep the max-heap equal in size to the min-heap
or larger by exactly one element.
-------------------------------------------------------
"""

import heapq


class MedianFinder:

    def __init__(self):
        self.lower = []  # Max-heap (negative values)
        self.upper = []  # Min-heap

    def addNum(self, num: int) -> None:
        if not self.lower or num <= -self.lower[0]:
            heapq.heappush(self.lower, -num)
        else:
            heapq.heappush(self.upper, num)

        # Balance the heaps.
        if len(self.lower) > len(self.upper) + 1:
            heapq.heappush(
                self.upper,
                -heapq.heappop(self.lower)
            )
        elif len(self.upper) > len(self.lower):
            heapq.heappush(
                self.lower,
                -heapq.heappop(self.upper)
            )

    def findMedian(self) -> float:
        if len(self.lower) == len(self.upper):
            return (-self.lower[0] + self.upper[0]) / 2.0

        return float(-self.lower[0])


# Usage:
# mf = MedianFinder()
# mf.addNum(1)
# mf.addNum(2)
# print(mf.findMedian())  # 1.5
# mf.addNum(3)
# print(mf.findMedian())  # 2.0