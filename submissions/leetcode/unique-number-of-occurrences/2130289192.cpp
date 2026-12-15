class Solution {
public:
    bool uniqueOccurrences(vector<int>& arr) {
        unordered_map<int, int> frequency;
        unordered_set<int> seen;

        for (int num : arr)
            frequency[num]++;

        for (auto& [num, count] : frequency) {
            if (seen.count(count))
                return false;

            seen.insert(count);
        }

        return true;
    }
};

/*
-------------------------------------------------------
Problem 1207. Unique Number of Occurrences

Approach : Frequency Map + Hash Set
Pattern  : Array / Hash Table

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
First count the occurrences of every distinct number.
Then use a set to ensure that no two numbers have the
same frequency.

If a frequency already exists in the set, return false.

-------------------------------------------------------
*/