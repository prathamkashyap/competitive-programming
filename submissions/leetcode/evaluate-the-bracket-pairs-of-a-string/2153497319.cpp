class Solution {
public:
    string evaluate(string s, vector<vector<string>>& knowledge) {
        unordered_map<string, string> mp;
        
        for (auto & entry : knowledge)
            mp[entry[0]] = entry[1];

        string ans;

        for (int i=0; i < s.size(); i++) {
            if (s[i] != '(') {
                ans += s[i];
                continue;
            }

            int j = i+1;

            while (s[j] != ')')
                j++;

            string key = s.substr(i+1, j - i - 1);

            if (mp.count(key))
                ans += mp[key];
            else
                ans += '?';

            i = j;
        }
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 1807. Evaluate the Bracket Pairs of a String

Approach : Hash Map + String Traversal
Pattern  : Hash Table, String, Simulation

Time      : O(n + m)
Aux Space : O(m)
Output    : O(n)

Key Insight:
Store all key-value pairs from knowledge in a hash map.

Traverse the string:
- Normal characters are added directly.
- For a bracket pair, extract the key and look it up.
- If the key exists, append its value.
- Otherwise, append '?'.

Because brackets are not nested, each character is
processed only once.

n = length of s
m = total size of knowledge

-------------------------------------------------------
*/