/*
-------------------------------------------------------
Problem 560. Subarray Sum Equals K

Approach : Prefix Sum + Hash Map
Pattern  : Arrays, Prefix Sum, Hashing

Time      : O(n) expected
Aux Space : O(n)

Key Insight:
If prefix is the current prefix sum, the number of
subarrays ending here with sum k equals the frequency
of (prefix - k) among previously seen prefix sums.

Initialize freq[0] = 1.

-------------------------------------------------------
*/

#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<long long, int> freq;
        freq[0] = 1;

        long long prefix = 0;
        int count = 0;

        for (int x : nums) {
            prefix += x;

            auto it = freq.find(prefix - k);
            if (it != freq.end()) {
                count += it->second;
            }

            freq[prefix]++;
        }

        return count;
    }
};