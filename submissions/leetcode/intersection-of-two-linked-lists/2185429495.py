# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, x):
#         self.val = x
#         self.next = None

"""
-------------------------------------------------------
Problem : 160. Intersection of Two Linked Lists
Approach: Two Pointers / Pointer Switching
Pattern : Linked List

Time      : O(m + n)
Aux Space : O(1)

Key Insight:
When a pointer reaches the end of one list, redirect
it to the head of the other list. Both pointers travel
the same total distance and meet at the intersection.
-------------------------------------------------------
"""


class Solution:
    def getIntersectionNode(self, headA, headB):
        pA = headA
        pB = headB

        while pA is not pB:
            pA = headB if pA is None else pA.next
            pB = headA if pB is None else pB.next

        return pA