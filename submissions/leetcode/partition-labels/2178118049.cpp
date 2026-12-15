/*
-------------------------------------------------------
Problem 763. Partition Labels

Approach : Greedy
Pattern  : Strings, Last Occurrence

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the last occurrence of every character.

Extend the current partition's end to include the
last occurrence of every character encountered.

When i == end, finalize the partition.

-------------------------------------------------------
*/

#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    vector<int> partitionLabels(string s) {
        vector<int> last(26, 0);

        for (int i = 0; i < s.size(); i++) {
            last[s[i] - 'a'] = i;
        }

        vector<int> ans;
        int start = 0;
        int end = 0;

        for (int i = 0; i < s.size(); i++) {
            end = max(end, last[s[i] - 'a']);

            if (i == end) {
                ans.push_back(end - start + 1);
                start = i + 1;
            }
        }

        return ans;
    }
};