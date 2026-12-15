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
Problem : 141. Linked List Cycle
Approach: Floyd's Cycle Detection
Pattern : Linked List / Fast and Slow Pointers

Time      : O(n)
Aux Space : O(1)

Key Insight:
If a cycle exists, fast and slow will eventually
meet. If fast reaches null, no cycle exists.
-------------------------------------------------------
*/

public class Solution {
    public boolean hasCycle(ListNode head) {
        ListNode slow = head;
        ListNode fast = head;

        while (fast != null && fast.next != null) {
            slow = slow.next;
            fast = fast.next.next;

            if (slow == fast) {
                return true;
            }
        }

        return false;
    }
}