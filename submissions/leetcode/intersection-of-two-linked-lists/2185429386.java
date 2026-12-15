/**
 * Definition for singly-linked list.
 * public class ListNode {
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
*/

public class Solution {
    public ListNode getIntersectionNode(ListNode headA, ListNode headB) {
        ListNode pA = headA;
        ListNode pB = headB;

        while (pA != pB) {
            pA = (pA == null) ? headB : pA.next;
            pB = (pB == null) ? headA : pB.next;
        }

        return pA;
    }
}