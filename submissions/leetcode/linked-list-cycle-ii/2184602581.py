# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, x):
#         self.val = x
#         self.next = None

"""
-------------------------------------------------------
Problem : 142. Linked List Cycle II
Approach: Floyd's Cycle Detection
Pattern : Linked List / Fast and Slow Pointers

Time      : O(n)
Aux Space : O(1)

Key Insight:
After the pointers meet inside the cycle, reset one
pointer to head. Move both pointers one step at a time.
Their next meeting point is the cycle's entry.
-------------------------------------------------------
"""


class Solution:
    def detectCycle(self, head):
        slow = head
        fast = head

        while fast is not None and fast.next is not None:
            slow = slow.next
            fast = fast.next.next

            if slow is fast:
                slow = head

                while slow is not fast:
                    slow = slow.next
                    fast = fast.next

                return slow

        return None