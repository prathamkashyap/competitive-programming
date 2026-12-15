/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode() {}
 *     ListNode(int val) { this.val = val; }
 *     ListNode(int val, ListNode next) { this.val = val; this.next = next; }
 * }
 */
/*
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
*/

class Solution {
    private ListNode split(ListNode head, int size) {
        if (head == null) {
            return null;
        }

        for (int i = 1; i < size && head.next != null; i++) {
            head = head.next;
        }

        ListNode next = head.next;
        head.next = null;

        return next;
    }

    public ListNode sortList(ListNode head) {
        if (head == null || head.next == null) {
            return head;
        }

        int n = 0;
        ListNode curr = head;

        while (curr != null) {
            n++;
            curr = curr.next;
        }

        ListNode dummy = new ListNode(0);
        dummy.next = head;

        for (int size = 1; size < n; size *= 2) {
            ListNode prev = dummy;
            curr = dummy.next;

            while (curr != null) {
                ListNode left = curr;
                ListNode right = split(left, size);

                curr = split(right, size);

                while (left != null && right != null) {
                    if (left.val <= right.val) {
                        prev.next = left;
                        left = left.next;
                    } else {
                        prev.next = right;
                        right = right.next;
                    }

                    prev = prev.next;
                }

                prev.next = (left != null) ? left : right;

                while (prev.next != null) {
                    prev = prev.next;
                }
            }
        }

        return dummy.next;
    }
}