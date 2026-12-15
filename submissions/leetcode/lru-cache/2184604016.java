/*
-------------------------------------------------------
Problem : 146. LRU Cache
Approach: Hash Map + Doubly Linked List
Pattern : Design / Cache

get()       : O(1) average
put()       : O(1) average
Aux Space   : O(capacity)

Key Insight:
The hash map locates nodes instantly.
The doubly linked list maintains usage order:
head.next is the most recently used node,
tail.prev is the least recently used node.
-------------------------------------------------------
*/

import java.util.HashMap;
import java.util.Map;

class LRUCache {
    private static class Node {
        int key;
        int value;
        Node prev;
        Node next;

        Node(int key, int value) {
            this.key = key;
            this.value = value;
        }
    }

    private final int capacity;
    private final Map<Integer, Node> cache;
    private final Node head;
    private final Node tail;

    public LRUCache(int capacity) {
        this.capacity = capacity;
        this.cache = new HashMap<>();

        head = new Node(0, 0);
        tail = new Node(0, 0);

        head.next = tail;
        tail.prev = head;
    }

    private void remove(Node node) {
        node.prev.next = node.next;
        node.next.prev = node.prev;
    }

    private void addToFront(Node node) {
        node.next = head.next;
        node.prev = head;

        head.next.prev = node;
        head.next = node;
    }

    public int get(int key) {
        if (!cache.containsKey(key)) {
            return -1;
        }

        Node node = cache.get(key);

        remove(node);
        addToFront(node);

        return node.value;
    }

    public void put(int key, int value) {
        if (cache.containsKey(key)) {
            Node node = cache.get(key);
            node.value = value;

            remove(node);
            addToFront(node);
            return;
        }

        if (cache.size() == capacity) {
            Node lru = tail.prev;

            remove(lru);
            cache.remove(lru.key);
        }

        Node node = new Node(key, value);
        cache.put(key, node);
        addToFront(node);
    }
}