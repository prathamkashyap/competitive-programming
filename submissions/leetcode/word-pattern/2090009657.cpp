/*

-------------------------------------------------------
Problem 290. Word Pattern

Approach : Two Hash Maps
Pattern  : Hashing, String

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Split the input string into words while traversing the
pattern simultaneously. Maintain two hash maps:
1. Character → Word
2. Word → Character
This enforces a one-to-one correspondence between
pattern characters and words.

-------------------------------------------------------

*/

#include <unordered_map>
#include <unordered_set>
#include <sstream>

using namespace std;

class Solution {
public:
    bool wordPattern(string pattern, string s) {
        unordered_map<char, string> p_to_w;
        unordered_map<string, char> w_to_p;
        istringstream ss(s);
        string word;
        int i = 0;
        
        while (ss >> word) {
            if (i >= pattern.size()) return false;

            char c = pattern[i];

            if (p_to_w.count(c) && p_to_w[c] != word) return false;
            if (w_to_p.count(word) && w_to_p[word] != c) return false;

            p_to_w[c] = word;
            w_to_p[word] = c;
            
            i++;
        }
        
        return i == pattern.size();
    }
};
