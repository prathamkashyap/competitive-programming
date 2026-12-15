// /*

// ## Complexity Analysis

// **Time Complexity:** `O(n log n)`
// - Sorting the citations takes `O(n log n)`.
// - One linear scan determines the H-index.

// **Space Complexity:** `O(1)` (excluding the sorting implementation)
// - No extra data structures are used.

// */

// class Solution {
// public:
//     int hIndex(vector<int>& citations) {
//         sort(citations.begin(), citations.end(), greater<int>());

//         int h = 0;

//         for (int i=0; i<citations.size(); i++) {
//             if (citations[i] >= i+1) {
//                 h = i+1;
//             }

//             else
//                 break;
//         }
//         return h;
//     }
// };


/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- One pass to fill the buckets.
- One backward pass to find the H-index.

**Space Complexity:** `O(n)`
- Uses an additional bucket array of size `n + 1`.

*/

class Solution{
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size();

        vector<int> bucket(n+1, 0);

        for (int c : citations) {
            if (c >= n) 
                bucket[n]++;
            else
                bucket[c]++;
        }

        int papers = 0;

        for (int h = n; h >= 0; h--) {
            papers += bucket[h];

            if (papers >= h) 
                return h;
        }

        return 0;
    }
};