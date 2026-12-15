class Solution {
public:
    bool isValid(string word) {
        if (word.length() < 3) {
            return false;
        }
        
        bool has_vowel = false;
        bool has_consonant = false;
        unordered_set<char> vowels = {'a', 'e', 'i', 'o', 'u', 'A', 'E', 'I', 'O', 'U'};
        
        for (char c : word) {
            if (!isalnum(c)) {
                return false;
            }
            
            if (isalpha(c)) {
                if (vowels.count(c)) {
                    has_vowel = true;
                } else {
                    has_consonant = true;
                }
            }
        }
        
        return has_vowel && has_consonant;
    }
};