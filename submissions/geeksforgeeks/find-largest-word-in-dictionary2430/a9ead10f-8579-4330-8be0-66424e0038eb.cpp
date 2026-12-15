class Solution {
public:
    string findLongestWord(string &s, vector<string> &d) {
        vector<vector<int>> pos(26);

        for (int i = 0; i < (int)s.size(); i++)
            pos[s[i] - 'a'].push_back(i);

        string ans = "";

        for (string &word : d) {
            int prev = -1;
            bool possible = true;

            for (char c : word) {
                auto it = upper_bound(pos[c - 'a'].begin(), pos[c - 'a'].end(), prev);

                if (it == pos[c - 'a'].end()) {
                    possible = false;
                    break;
                }

                prev = *it;
            }

            if (possible) {
                if (word.size() > ans.size() ||
                    (word.size() == ans.size() && word < ans)) {
                    ans = word;
                }
            }
        }

        return ans;
    }
};