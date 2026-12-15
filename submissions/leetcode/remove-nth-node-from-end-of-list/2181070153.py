# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
"""
-------------------------------------------------------
Problem : 19. Remove Nth Node From End of List
Approach: Two Pointers + Dummy Node
Pattern : Linked List / Fast and Slow Pointers

Time      : O(L)
Aux Space : O(1)

Key Insight:
Move fast n steps ahead, then move both pointers
until fast reaches the last node.
slow.next is the node to remove.
-------------------------------------------------------
"""


class Solution:
    def removeNthFromEnd(self, head, n):
        dummy = ListNode(0, head)

        fast = dummy
        slow = dummy

        for _ in range(n):
            fast = fast.next

        while fast.next:
            fast = fast.next
            slow = slow.next

        slow.next = slow.next.next

        return dummy.next