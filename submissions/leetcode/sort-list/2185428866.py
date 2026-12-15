# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
"""
-------------------------------------------------------
Problem : 148. Sort List
Approach: Bottom-Up Merge Sort
Pattern : Linked List / Divide and Conquer

Time      : O(n log n)
Aux Space : O(1)

Key Insight:
Repeatedly merge adjacent sorted sublists.
Double the sublist size after every pass.
Iterative merging avoids recursion stack space.
-------------------------------------------------------
"""


class Solution:
    def split(self, head, size):
        if head is None:
            return None

        for _ in range(1, size):
            if head.next is None:
                break
            head = head.next

        next_node = head.next
        head.next = None

        return next_node

    def sortList(self, head):
        if head is None or head.next is None:
            return head

        n = 0
        curr = head

        while curr:
            n += 1
            curr = curr.next

        dummy = ListNode(0)
        dummy.next = head

        size = 1

        while size < n:
            prev = dummy
            curr = dummy.next

            while curr:
                left = curr
                right = self.split(left, size)

                curr = self.split(right, size)

                while left and right:
                    if left.val <= right.val:
                        prev.next = left
                        left = left.next
                    else:
                        prev.next = right
                        right = right.next

                    prev = prev.next

                prev.next = left if left else right

                while prev.next:
                    prev = prev.next

            size *= 2

        return dummy.next