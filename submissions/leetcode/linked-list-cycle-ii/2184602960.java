/**
 * Definition for singly-linked list.
 * class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode(int x) {
 *         val = x;
 *         next = null;
 *     }
 * }
 */
/*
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
*/

public class Solution {
    public ListNode detectCycle(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;

        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;

            if (slow == fast) {
                slow = head;

                while (slow != fast) {
                    slow = slow.next;
                    fast = fast.next;
                }

                return slow;
            }
        }

        return null;
    }
}