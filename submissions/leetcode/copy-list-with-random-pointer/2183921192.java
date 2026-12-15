/*
// Definition for a Node.
class Node {
    int val;
    Node next;
    Node random;

    public Node(int val) {
        this.val = val;
        this.next = null;
        this.random = null;
    }
}
*/
/*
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
*/

import java.util.HashMap;
import java.util.Map;

class Solution {
    public Node copyRandomList(Node head) {
        if (head == null) {
            return null;
        }

        Map<Node, Node> copied = new HashMap<>();

        Node curr = head;

        while (curr != null) {
            copied.put(curr, new Node(curr.val));
            curr = curr.next;
        }

        curr = head;

        while (curr != null) {
            Node copy = copied.get(curr);

            copy.next = curr.next == null
                ? null
                : copied.get(curr.next);

            copy.random = curr.random == null
                ? null
                : copied.get(curr.random);

            curr = curr.next;
        }

        return copied.get(head);
    }
}