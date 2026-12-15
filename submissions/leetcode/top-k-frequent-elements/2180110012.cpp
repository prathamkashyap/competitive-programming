/*
-------------------------------------------------------
Problem : 347. Top K Frequent Elements
Approach: Hash Map + Bucket Sort
Pattern : Frequency Counting

Time      : O(n)
Aux Space : O(n)

Key Insight:
Bucket index represents the frequency of an element.
Traverse buckets in descending order to collect the
k most frequent elements.
-------------------------------------------------------
*/

#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;

        for (int num : nums) {
            freq[num]++;
        }

        vector<vector<int>> buckets(nums.size() + 1);

        for (const auto& entry : freq) {
            int num = entry.first;
            int count = entry.second;
            buckets[count].push_back(num);
        }

        vector<int> result;

        for (int i = static_cast<int>(nums.size()); i >= 1; i--) {
            for (int num : buckets[i]) {
                result.push_back(num);

                if (static_cast<int>(result.size()) == k) {
                    return result;
                }
            }
        }

        return result;
    }
};