class Solution {
public:
    string toLower(const string& s) {
        string res = s;
        for (auto& c : res) c = tolower(c);
        return res;
    }

    string maskVowels(const string& s) {
        string res = toLower(s);
        for (auto& c : res) {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                c = '*';
            }
        }
        return res;
    }

    vector<string> spellchecker(vector<string>& wordlist, vector<string>& queries) {
        unordered_set<string> exact(wordlist.begin(), wordlist.end());
        unordered_map<string, string> caseInsensitive;
        unordered_map<string, string> vowelMasked;

        for (auto& word : wordlist) {
            string low = toLower(word);
            if (caseInsensitive.find(low) == caseInsensitive.end()) {
                caseInsensitive[low] = word;
            }
            string masked = maskVowels(word);
            if (vowelMasked.find(masked) == vowelMasked.end()) {
                vowelMasked[masked] = word;
            }
        }

        vector<string> result;
        for (auto& query : queries) {
            if (exact.count(query)) {
                result.push_back(query);
            }
            else {
                string low = toLower(query);
                if (caseInsensitive.find(low) != caseInsensitive.end()) {
                    result.push_back(caseInsensitive[low]);
                } 
                else {
                    string masked = maskVowels(query);
                    if (vowelMasked.find(masked) != vowelMasked.end()) {
                        result.push_back(vowelMasked[masked]);
                    } 
                    else {
                        result.push_back("");
                    }
                }
            }
        }
        return result;
    }
};