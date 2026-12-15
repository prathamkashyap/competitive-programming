/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
private:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;

        while (curr != nullptr) {
            ListNode* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        return prev;
    }

public:
    bool isPalindrome(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return true;
        }

        ListNode* slow = head;
        ListNode* fast = head;

        // Find the middle of the linked list
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // Skip the middle node for odd-length lists
        if (fast != nullptr) {
            slow = slow->next;
        }

        // Reverse the second half
        ListNode* secondHalf = reverseList(slow);
        ListNode* secondHalfHead = secondHalf;

        ListNode* firstHalf = head;
        bool result = true;

        // Compare both halves
        while (secondHalf != nullptr) {
            if (firstHalf->val != secondHalf->val) {
                result = false;
                break;
            }

            firstHalf = firstHalf->next;
            secondHalf = secondHalf->next;
        }

        // Restore the original linked list
        reverseList(secondHalfHead);

        return result;
    }
};