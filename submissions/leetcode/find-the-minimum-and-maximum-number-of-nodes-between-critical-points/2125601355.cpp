/*
-------------------------------------------------------
Problem 2058. Find the Minimum and Maximum Number of
              Nodes Between Critical Points

Approach : Linked List Traversal
Pattern  : Linked List / Tracking Positions

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
A critical point is a local maximum or minimum.

Track the positions of critical points while traversing:
- The minimum distance is the smallest gap between
  consecutive critical points.
- The maximum distance is the gap between the first
  and last critical points.

If fewer than two critical points exist, return [-1, -1].

-------------------------------------------------------
*/

class Solution {
public:
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        int first = -1;
        int last = -1;
        int minDist = INT_MAX;

        ListNode* prev = head;
        ListNode* curr = head->next;

        int pos = 1;

        while (curr && curr->next) {
            if ((curr->val > prev->val && curr->val > curr->next->val) ||
                (curr->val < prev->val && curr->val < curr->next->val)) {

                if (first == -1) {
                    first = pos;
                } else {
                    minDist = min(minDist, pos - last);
                }

                last = pos;
            }

            prev = curr;
            curr = curr->next;
            pos++;
        }

        if (first == last)
            return {-1, -1};

        return {minDist, last - first};
    }
};