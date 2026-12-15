# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
"""
-------------------------------------------------------
Problem : 2. Add Two Numbers
Approach: Linked List Traversal + Carry
Pattern : Linked List / Elementary Addition

Time      : O(max(m, n))
Aux Space : O(1), excluding the output list

Key Insight:
Add corresponding digits along with the carry.
Create a new node for sum % 10 and update the carry
using sum // 10.
-------------------------------------------------------
"""


class Solution:
    def addTwoNumbers(self, l1, l2):
        dummy = ListNode(0)
        curr = dummy

        carry = 0

        while l1 or l2 or carry:
            total = carry

            if l1:
                total += l1.val
                l1 = l1.next

            if l2:
                total += l2.val
                l2 = l2.next

            carry = total // 10
            curr.next = ListNode(total % 10)
            curr = curr.next

        return dummy.next