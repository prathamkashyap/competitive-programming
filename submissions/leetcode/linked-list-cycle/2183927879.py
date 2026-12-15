# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, x):
#         self.val = x
#         self.next = None

"""
-------------------------------------------------------
Problem : 141. Linked List Cycle
Approach: Floyd's Cycle Detection
Pattern : Linked List / Fast and Slow Pointers

Time      : O(n)
Aux Space : O(1)

Key Insight:
If a cycle exists, fast and slow will eventually
meet. If fast reaches None, no cycle exists.
-------------------------------------------------------
"""

class Solution:
    def hasCycle(self, head):
        slow = head
        fast = head

        while fast is not None and fast.next is not None:
            slow = slow.next
            fast = fast.next.next

            if slow is fast:
                return True

        return False