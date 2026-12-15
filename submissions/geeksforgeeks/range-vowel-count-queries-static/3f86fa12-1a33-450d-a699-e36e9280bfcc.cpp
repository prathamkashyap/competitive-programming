class Solution {
public:
    vector<int> countVowels(string &s, vector<vector<int>> &queries) {
        int n = s.size();
        vector<int> prefix(n + 1, 0);

        for (int i = 0; i < n; i++) {
            char c = s[i];

            prefix[i + 1] = prefix[i] +
                (c == 'a' || c == 'e' || c == 'i' ||
                 c == 'o' || c == 'u');
        }

        vector<int> ans;
        ans.reserve(queries.size());

        for (const auto& q : queries) {
            ans.push_back(prefix[q[1] + 1] - prefix[q[0]]);
        }

        return ans;
    }
};