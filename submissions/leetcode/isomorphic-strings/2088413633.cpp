/*

-------------------------------------------------------
Problem 205. Isomorphic Strings

Approach : Two Hash Maps
Pattern  : Hashing, String

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain two hash maps to enforce a one-to-one mapping
between characters of both strings. One map stores the
mapping from s to t, while the other stores the reverse
mapping from t to s. If either mapping is violated, the
strings are not isomorphic.

-------------------------------------------------------

*/

class Solution {
public:
    bool isIsomorphic(string s, string t) {
        if (s.length() != t.length()) return false;
        
        unordered_map<char, char> mapS, mapT;
        
        for (int i = 0; i < s.length(); i++) {
            char c1 = s[i], c2 = t[i];

            if ((mapS.count(c1) && mapS[c1] != c2) || 
                (mapT.count(c2) && mapT[c2] != c1)) {
                return false;
            }

            mapS[c1] = c2;
            mapT[c2] = c1;
        }
        return true;
    }
};
