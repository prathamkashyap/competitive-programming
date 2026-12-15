#include <iostream>
#include <vector>

using namespace std;

struct SinglyLinkedListNode {
    int data;
    SinglyLinkedListNode* next;

    SinglyLinkedListNode(int value) {
        data = value;
        next = nullptr;
    }
};

int findMergeNode(SinglyLinkedListNode* head1, SinglyLinkedListNode* head2) {
    SinglyLinkedListNode* a = head1;
    SinglyLinkedListNode* b = head2;

    while (a != b) {
        a = (a == nullptr) ? head2 : a->next;
        b = (b == nullptr) ? head1 : b->next;
    }

    return a->data;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int index;
        cin >> index;

        int list1Count;
        cin >> list1Count;

        vector<SinglyLinkedListNode*> list1(list1Count);

        for (int i = 0; i < list1Count; i++) {
            int value;
            cin >> value;
            list1[i] = new SinglyLinkedListNode(value);

            if (i > 0)
                list1[i - 1]->next = list1[i];
        }

        int list2Count;
        cin >> list2Count;

        vector<SinglyLinkedListNode*> list2(list2Count);

        for (int i = 0; i < list2Count; i++) {
            int value;
            cin >> value;
            list2[i] = new SinglyLinkedListNode(value);

            if (i > 0)
                list2[i - 1]->next = list2[i];
        }

        if (list2Count > 0 && index >= 0 && index < list1Count) {
            list2.back()->next = list1[index];
        }

        cout << findMergeNode(list1[0], list2[0]) << '\n';

        for (auto node : list2)
            delete node;

        for (int i = 0; i < list1Count; i++) {
            if (i == index)
                break;
            delete list1[i];
        }

        for (int i = index + 1; i < list1Count; i++)
            delete list1[i];
    }

    return 0;
}
