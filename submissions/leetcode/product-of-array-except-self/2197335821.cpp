/*

Why is this solution rejected?
1. Division is Used ❌ (Main Reason)
2. Incorrect for Multiple Zeroes ❌
3. Integer Overflow ❌

## Complexity Analysis

**Time Complexity:** `O(n²)` (Worst Case)

- One pass computes the product of all elements.
- One pass computes the answer.
- For every zero in the array, another full traversal is performed.
- In the worst case (all elements are zero), this results in `O(n²)` time.

**Space Complexity:** `O(n)`

- The output array of size `n` is used.
- No additional auxiliary data structures are required.

*/

// class Solution {
// public:
//     vector<int> productExceptSelf(vector<int>& nums) {
//         int maxProduct = 1;
//         int n = nums.size();

//         for (int i=0; i<n; i++) {
//             maxProduct *= nums[i];
//         }

//         vector<int> productArray(n);
//         for (int i=0; i<n; i++) {
//             if (nums[i] != 0)
//                 productArray[i] = maxProduct/nums[i];

//             else {
//                 int val=1;
//                 for (int j=0; j<n; j++) {
//                     if (i != j)
//                         val *= nums[j];
//                 }
//                 productArray[i] =  val;
//             }
//         }


//         return productArray;

//     }
// };


/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- One pass computes prefix products.
- One pass computes suffix products and final answers.

**Space Complexity:** `O(1)` (excluding the output array)
- Only one extra variable (`suffix`) is used.
- The output array is not counted as extra space.

*/

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();

        vector<int> answer(n, 1);

        for (int i=1; i<n; i++) {
            answer[i] = answer[i-1] * nums[i-1];
        }

        int suffix = 1;

        for (int i=n-1; i>=0; i--) {
            answer[i] *= suffix;
            suffix *= nums[i];
        }

        return answer;
    }
};