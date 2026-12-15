class Solution {
public:
    string convert(string s, int numRows) {
        // Edge case: single row or string shorter than rows
        if (numRows == 1 || s.length() <= numRows) return s;
        
        vector<string> rows(numRows);
        int currentRow = 0;
        int direction = -1;  // -1 for up, 1 for down
        
        for (char c : s) {
            rows[currentRow] += c;
            
            // Change direction at top or bottom
            if (currentRow == 0 || currentRow == numRows - 1) {
                direction = -direction;
            }
            
            currentRow += direction;
        }
        
        // Concatenate all rows
        string result = "";
        for (string row : rows) {
            result += row;
        }
        
        return result;
    }
};
