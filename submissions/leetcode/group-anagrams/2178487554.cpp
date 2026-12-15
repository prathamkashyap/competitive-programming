/*
-------------------------------------------------------
Problem 49. Group Anagrams

Approach : Hash Map + Sorting
Pattern  : Strings, Hashing

Time      : O(n * k log k)
Aux Space : O(n * k)

Key Insight:
Anagrams have the same sorted representation.
Use the sorted string as the hash map key and group
all strings that share that key.

n = number of strings
k = maximum string length

-------------------------------------------------------
*/

#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;

        for (const string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());
            groups[key].push_back(s);
        }

        vector<vector<string>> ans;

        for (auto& entry : groups) {
            ans.push_back(entry.second);
        }

        return ans;
    }
};