/*

-------------------------------------------------------
Problem 3514. Number of Unique XOR Triplets II

Approach : Pair XOR Enumeration + Hash Set
Pattern  : Bit Manipulation, Hashing

Time      : O(n²)
Aux Space : O(n²)
Output    : O(1)

Key Insight:
Since XOR is associative,

    a ^ b ^ c = (a ^ b) ^ c

First compute all distinct XOR values of pairs, then XOR
each pair value with every element. Store the resulting
triplet XORs in a set and return the number of unique
values.

-------------------------------------------------------

*/

class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        int n = nums.size();

        if (n == 1)
            return 1;

        unordered_set<int> pairXor;
        unordered_set<int> tripletXor;

        // Compute all distinct pair XORs
        for (int i=0; i<n; i++) {
            pairXor.insert(nums[i] ^ nums[i]);

            for (int j=i+1; j<n; j++) {
                pairXor.insert(nums[i] ^ nums[j]);
            }
        }

        // Form triplet XORs
        for (int x : pairXor) {
            for (int num : nums) {
                tripletXor.insert(x ^ num);
            }
        }

        return tripletXor.size();
    }
};