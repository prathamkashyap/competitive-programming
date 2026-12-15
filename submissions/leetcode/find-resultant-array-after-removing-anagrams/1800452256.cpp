class Solution {
public:
    // Approach 1: Using character frequency counting
    vector<string> removeAnagrams(vector<string>& words) {
        vector<string> result;
        
        for (int i = 0; i < words.size(); i++) {
            // Add the first word or words that are not anagrams of the previous
            if (result.empty() || !isAnagram(result.back(), words[i])) {
                result.push_back(words[i]);
            }
            // If current word is anagram of last result word, skip it
        }
        
        return result;
    }
    
    // Approach 2: Using sorted strings (Alternative)
    vector<string> removeAnagrams_v2(vector<string>& words) {
        vector<string> result;
        string prevSorted = "";
        
        for (const string& word : words) {
            string sorted = word;
            sort(sorted.begin(), sorted.end());
            
            // Only add if sorted form differs from previous
            if (sorted != prevSorted) {
                result.push_back(word);
                prevSorted = sorted;
            }
        }
        
        return result;
    }
    
private:
    bool isAnagram(const string& s1, const string& s2) {
        // If lengths differ, they can't be anagrams
        if (s1.length() != s2.length()) {
            return false;
        }
        
        // Count frequency of characters in both strings
        vector<int> count(26, 0);
        
        for (char c : s1) {
            count[c - 'a']++;
        }
        
        for (char c : s2) {
            count[c - 'a']--;
        }
        
        // If all counts are 0, they are anagrams
        for (int i = 0; i < 26; i++) {
            if (count[i] != 0) {
                return false;
            }
        }
        
        return true;
    }
};