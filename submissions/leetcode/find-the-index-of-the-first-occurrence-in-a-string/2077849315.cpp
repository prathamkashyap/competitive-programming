/*

--------------------------------------------------------------
Problem 28. Find the Index of the First Occurrence in a String

Approach : Built-in String Search (std::string::find)
Pattern  : String

Time      : O(n × m)*
Aux Space : O(1)
Output    : O(1)

Key Insight:
Use the STL function `find()` to search for the first
occurrence of `needle` in `haystack`. It returns the
starting index if found, otherwise `string::npos` (-1
after implicit conversion to int).

*Note:
The C++ Standard does not guarantee a specific algorithm
for `std::string::find()`. In the worst case, it can be
considered O(n × m), where:
    n = haystack.length()
    m = needle.length()

--------------------------------------------------------------

*/

// class Solution {
// public:
//     int strStr(string haystack, string needle) {
//         return haystack.find(needle);
//     }
// };


/*

-------------------------------------------------------
Problem 28. Find the Index of the First Occurrence in a String

Approach : Knuth-Morris-Pratt (KMP)
Pattern  : String Matching

Time      : O(n + m)
Aux Space : O(m)
Output    : O(1)

Key Insight:
Precompute the LPS (Longest Prefix Suffix) array for the
pattern. Whenever a mismatch occurs, use the LPS array to
skip unnecessary comparisons instead of restarting from
the beginning.

-------------------------------------------------------

*/

class Solution {
public:
    vector<int> buildLPS(string& pattern) {
        int m = pattern.size();
        vector<int> lps(m, 0);

        int len = 0;
        int i = 1;

        while (i < m) {
            if (pattern[i] == pattern[len]) {
                len++;
                lps[i] = len;
                i++;
            }
            else {
                if (len != 0) {
                    len = lps[len - 1];
                }
                else {
                    lps[i] = 0;
                    i++;
                }
            }
        }

        return lps;
    }

    int strStr(string haystack, string needle) {
        if (needle.empty()) return 0;

        vector<int> lps = buildLPS(needle);

        int i = 0;   // haystack pointer
        int j = 0;   // needle pointer

        while (i < haystack.size()) {

            if (haystack[i] == needle[j]) {
                i++;
                j++;
            }

            if (j == needle.size()) {
                return i - j;
            }
            else if (i < haystack.size() && haystack[i] != needle[j]) {

                if (j != 0)
                    j = lps[j - 1];
                else
                    i++;
            }
        }

        return -1;
    }
};