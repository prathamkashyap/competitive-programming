# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
"""
-------------------------------------------------------
Problem : 25. Reverse Nodes in k-Group
Approach: Iterative Reversal + Dummy Node
Pattern : Linked List / Pointer Manipulation

Time      : O(n)
Aux Space : O(1)

Key Insight:
Find each complete group of k nodes and reverse its
links. Leave the final incomplete group unchanged.
-------------------------------------------------------
"""


class Solution:
    def reverseKGroup(self, head, k):
        dummy = ListNode(0)
        dummy.next = head

        group_prev = dummy

        while True:
            kth = group_prev

            for _ in range(k):
                if kth is None:
                    break
                kth = kth.next

            if kth is None:
                break

            group_next = kth.next
            prev = group_next
            curr = group_prev.next

            while curr is not group_next:
                next_node = curr.next
                curr.next = prev
                prev = curr
                curr = next_node

            old_group_start = group_prev.next
            group_prev.next = kth
            group_prev = old_group_start

        return dummy.next