# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
"""
-------------------------------------------------------
Problem : 24. Swap Nodes in Pairs
Approach: Iterative Pointer Manipulation
Pattern : Linked List

Time      : O(n)
Aux Space : O(1)

Key Insight:
Rewire pointers to swap adjacent nodes without
changing their values. A dummy node handles swapping
the head with the second node.
-------------------------------------------------------
"""


class Solution:
    def swapPairs(self, head):
        dummy = ListNode(0, head)
        prev = dummy

        while prev.next and prev.next.next:
            first = prev.next
            second = first.next

            first.next = second.next
            second.next = first
            prev.next = second

            prev = first

        return dummy.next