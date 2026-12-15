"""
# Definition for a Node.
class Node:
    def __init__(self, x: int, next: 'Node' = None, random: 'Node' = None):
        self.val = int(x)
        self.next = next
        self.random = random
"""
"""
-------------------------------------------------------
Problem : 138. Copy List with Random Pointer
Approach: Hash Map + Two Passes
Pattern : Linked List / Deep Copy

Time      : O(n)
Aux Space : O(n)

Key Insight:
Map each original node to its copy. Then connect
the copied nodes using the original next and random
pointers through the hash map.
-------------------------------------------------------
"""


class Solution:
    def copyRandomList(self, head):
        if head is None:
            return None

        copied = {}
        curr = head

        while curr is not None:
            copied[curr] = Node(curr.val)
            curr = curr.next

        curr = head

        while curr is not None:
            copy = copied[curr]

            copy.next = copied.get(curr.next)
            copy.random = copied.get(curr.random)

            curr = curr.next

        return copied[head]