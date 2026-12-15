class Solution {
public:
    char kthCharacter(int k) {
        string s = "a";
        
        while (s.length() < k) {
            string next_part = "";
            for (char c : s) {
                next_part += (char)(c + 1);
            }
            s += next_part;
        }
        
        return s[k - 1];
    }
};