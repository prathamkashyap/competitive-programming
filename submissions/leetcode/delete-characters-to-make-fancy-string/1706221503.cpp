class Solution {
public:
    string makeFancyString(string s) {
        string result = "";
        
        for (char c : s) {
            if (result.length() >= 2 && result[result.length() - 1] == c && result[result.length() - 2] == c) {
                continue;
            }
            result += c;
        }
        
        return result;
    }
};