#include <iostream>
#include <vector>

using namespace std;

struct SinglyLinkedListNode {
    int data;
    SinglyLinkedListNode* next;

    SinglyLinkedListNode(int nodeData) {
        data = nodeData;
        next = nullptr;
    }
};

int has_cycle(SinglyLinkedListNode* head) {
    SinglyLinkedListNode* slow = head;
    SinglyLinkedListNode* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return 1;
    }

    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tests;
    cin >> tests;

    while (tests--) {
        int index;
        cin >> index;

        int llist_count;
        cin >> llist_count;

        vector<SinglyLinkedListNode*> nodes(llist_count);

        for (int i = 0; i < llist_count; i++) {
            int value;
            cin >> value;
            nodes[i] = new SinglyLinkedListNode(value);

            if (i > 0)
                nodes[i - 1]->next = nodes[i];
        }

        if (llist_count > 0 && index >= 0 && index < llist_count)
            nodes[llist_count - 1]->next = nodes[index];

        cout << has_cycle(llist_count > 0 ? nodes[0] : nullptr) << '\n';

        if (llist_count > 0) {
            if (index >= 0 && index < llist_count) {
                nodes[llist_count - 1]->next = nullptr;
            }

            for (auto node : nodes)
                delete node;
        }
    }

    return 0;
}
