/*
-------------------------------------------------------
Problem 443. String Compression

Approach : Two Pointers
Pattern  : In-place Array Modification

Time      : O(n)
Aux Space : O(1)

Key Insight:
Use `read` to find consecutive groups and `write` to
store the compressed result in-place.

For each group:
- Write the character once.
- If its count is greater than 1, write each digit
  of the count separately.

-------------------------------------------------------
*/

class Solution {
public:
    int compress(vector<char>& chars) {
        int n = chars.size();
        int read = 0;
        int write = 0;

        while (read < n) {
            char current = chars[read];
            int start = read;

            while (read < n && chars[read] == current)
                read++;

            int count = read - start;

            chars[write++] = current;

            if (count > 1) {
                string freq = to_string(count);

                for (char c : freq)
                    chars[write++] = c;
            }
        }

        return write;
    }
};