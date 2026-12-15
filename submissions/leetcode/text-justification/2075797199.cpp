/*

## Complexity Analysis

**Time Complexity:** `O(n × maxWidth)`
- Each word is processed exactly once while forming lines.
- Constructing each justified line requires writing up to `maxWidth` characters.
- Across all lines, the total work is proportional to the output size.

**Space Complexity:** `O(maxWidth)` (excluding the output)
- A temporary string of length at most `maxWidth` is used to construct each line.
- The returned vector of justified lines is not counted as auxiliary space.

*/

class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string> result;
        int n = words.size();
        int i = 0;

        while (i < n) {

            int j = i;
            int letters = 0;

            while (j < n &&
                   letters + words[j].size() + (j - i) <= maxWidth) {
                letters += words[j].size();
                j++;
            }

            int gaps = j - i - 1;
            string line;

            if (j == n || gaps == 0) {

                for (int k = i; k < j; k++) {
                    line += words[k];
                    if (k != j - 1)
                        line += ' ';
                }

                line += string(maxWidth - line.size(), ' ');
            }
            else {

                int spaces = maxWidth - letters;
                int base = spaces / gaps;
                int extra = spaces % gaps;

                for (int k = i; k < j; k++) {

                    line += words[k];

                    if (k != j - 1) {

                        line += string(base, ' ');

                        if (extra > 0) {
                            line += ' ';
                            extra--;
                        }
                    }
                }
            }

            result.push_back(line);
            i = j;
        }

        return result;
    }
};