# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
"""
-------------------------------------------------------
Problem : 23. Merge k Sorted Lists
Approach: Min-Heap / Priority Queue
Pattern : Linked List / K-Way Merge

Time      : O(N log k)
Aux Space : O(k)

Key Insight:
Keep the smallest available node from each list
in a min-heap. Extract the minimum, append it to
the result, and insert its next node if available.
-------------------------------------------------------
"""

import heapq
from typing import List, Optional


class Solution:
    def mergeKLists(
        self, lists: List[Optional['ListNode']]
    ) -> Optional['ListNode']:
        heap = []
        counter = 0

        for node in lists:
            if node is not None:
                heapq.heappush(heap, (node.val, counter, node))
                counter += 1

        dummy = ListNode(0)
        curr = dummy

        while heap:
            _, _, node = heapq.heappop(heap)

            curr.next = node
            curr = curr.next

            if node.next is not None:
                heapq.heappush(
                    heap,
                    (node.next.val, counter, node.next)
                )
                counter += 1

        curr.next = None

        return dummy.next