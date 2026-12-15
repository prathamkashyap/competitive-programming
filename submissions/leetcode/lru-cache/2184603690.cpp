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

#include <unordered_map>

using namespace std;

class LRUCache {
private:
    struct Node {
        int key, value;
        Node* prev;
        Node* next;

        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<int, Node*> cache;
    Node* head;
    Node* tail;

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void addToFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int capacity) : capacity(capacity) {
        head = new Node(0, 0);
        tail = new Node(0, 0);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (cache.find(key) == cache.end()) {
            return -1;
        }

        Node* node = cache[key];
        remove(node);
        addToFront(node);

        return node->value;
    }

    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            node->value = value;
            remove(node);
            addToFront(node);
            return;
        }

        if (static_cast<int>(cache.size()) == capacity) {
            Node* lru = tail->prev;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }

        Node* node = new Node(key, value);
        cache[key] = node;
        addToFront(node);
    }
};