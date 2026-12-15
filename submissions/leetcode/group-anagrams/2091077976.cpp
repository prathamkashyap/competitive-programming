/*

-------------------------------------------------------
Problem 49. Group Anagrams

Approach : Hash Map + Sorting
Pattern  : Hashing, String

Time      : O(n × k log k)
Aux Space : O(n × k)
Output    : O(n × k)

Key Insight:
Sort the characters of each string to obtain a
canonical representation. All anagrams produce the same
sorted string, allowing them to be grouped together
using a hash map.

-------------------------------------------------------

*/

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> mp;
        for (string s : strs) {
            string key = s;
            sort(key.begin(), key.end()); // sort letters to form key
            mp[key].push_back(s);
        }

        vector<vector<string>> ans;
        for (auto& it : mp) {
            ans.push_back(it.second);
        }
        return ans;
    }
};
