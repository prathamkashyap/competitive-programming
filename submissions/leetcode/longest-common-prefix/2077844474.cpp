/*

-------------------------------------------------------
Problem 14. Longest Common Prefix
Approach : Sorting + Compare First & Last String
Pattern  : Sorting, String
-------------------------------------------------------

Complexity

| Metric            | Value                                        |
|-------------------|----------------------------------------------|
| Time              | O(n log n × m)                               |
| Auxiliary Space   | O(m) *(O(1) if using string references)*     |
| Output Space      | O(m)                                         |

-------------------------------------------------------

Key Observation:
After sorting lexicographically, the LCP of all strings is
the common prefix of the first and last strings.

-------------------------------------------------------

*/

class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        if(strs.empty()) return "";
        sort(strs.begin(), strs.end());
        string first = strs[0], last = strs.back();
        int i=0;
        while(i < first.size() && first[i] == last[i]){
            i++;
        }
        return first.substr(0,i);
    }
};