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
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* temp = head;

        while (temp && temp->next) {
            if (temp->val == temp->next->val) {
                temp->next = temp->next->next;  
            } else {
                temp = temp->next;  
            }
        }

        return head;
    }
    
    // // Remove all duolicates
    // ListNode* deleteDuplicates(ListNode* head) {
    //     if (!head || !head->next){
    //         return head;
    //     }

    //     ListNode* temp = new ListNode(0, head);
    //     ListNode* prev = temp;  
    //     ListNode* curr = head;

    //     while(curr) {
    //         bool isDuplicate = false;
    //         while (curr->next && curr->val == curr->next->val) {
    //             curr = curr->next;
    //             isDuplicate = true;
    //         }

    //         if (isDuplicate) {
    //             prev->next = curr->next;
    //         } else {
    //             prev = prev->next;
    //         }

    //         curr = curr->next;
    //     }
    //     return temp->next;
    // }
};