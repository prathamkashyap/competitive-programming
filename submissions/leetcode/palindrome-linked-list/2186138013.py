# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
class Solution:
    def reverseList(self, head):
        prev = None
        curr = head

        while curr:
            next_node = curr.next
            curr.next = prev
            prev = curr
            curr = next_node

        return prev

    def isPalindrome(self, head):
        if not head or not head.next:
            return True

        slow = head
        fast = head

        # Find the middle of the linked list
        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next

        # Skip the middle node for odd-length lists
        if fast:
            slow = slow.next

        # Reverse the second half
        second_half = self.reverseList(slow)
        second_half_head = second_half

        first_half = head
        result = True

        # Compare both halves
        while second_half:
            if first_half.val != second_half.val:
                result = False
                break

            first_half = first_half.next
            second_half = second_half.next

        # Restore the original linked list
        self.reverseList(second_half_head)

        return result