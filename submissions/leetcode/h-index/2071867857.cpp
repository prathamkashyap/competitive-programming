/*

## Complexity Analysis

**Time Complexity:** `O(n log n)`
- Sorting the citations takes `O(n log n)`.
- One linear scan determines the H-index.

**Space Complexity:** `O(1)` (excluding the sorting implementation)
- No extra data structures are used.

*/

class Solution {
public:
    int hIndex(vector<int>& citations) {
        sort(citations.begin(), citations.end(), greater<int>());

        int h = 0;

        for (int i=0; i<citations.size(); i++) {
            if (citations[i] >= i+1) {
                h = i+1;
            }

            else
                break;
        }
        return h;
    }
};