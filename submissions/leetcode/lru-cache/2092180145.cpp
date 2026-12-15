/*

-------------------------------------------------------
Problem 146. LRU Cache

Approach : Hash Map + Doubly Linked List
Pattern  : Design, Linked List, Hashing

Time      : O(1) per operation
Aux Space : O(capacity)
Output    : O(1)

Key Insight:
Use a hash map for constant-time access to cache nodes
and a doubly linked list to maintain the usage order.
Whenever a key is accessed or inserted, move its node
to the front (most recently used). When the cache is
full, evict the node at the back (least recently used).

-------------------------------------------------------

*/

class LRUCache {
private:
    class Node {
    public:
        int key, value;
        Node *prev, *next;

        Node(int k, int v) {
            key = k;
            value = v;
            prev = next = nullptr;
        }
    };

    int capacity;
    unordered_map<int, Node*> cache;
    Node *head, *tail;

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insert(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int capacity) {
        this->capacity = capacity;

        head = new Node(0, 0);
        tail = new Node(0, 0);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (!cache.count(key))
            return -1;

        Node* node = cache[key];

        remove(node);
        insert(node);

        return node->value;
    }

    void put(int key, int value) {
        if (cache.count(key)) {
            Node* node = cache[key];

            node->value = value;

            remove(node);
            insert(node);

            return;
        }

        if (cache.size() == capacity) {
            Node* lru = tail->prev;

            remove(lru);
            cache.erase(lru->key);

            delete lru;
        }

        Node* node = new Node(key, value);

        cache[key] = node;
        insert(node);
    }
};
/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */