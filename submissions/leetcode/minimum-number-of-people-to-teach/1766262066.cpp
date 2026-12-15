class Solution {
public:
    int minimumTeachings(int n, vector<vector<int>>& languages, vector<vector<int>>& friendships) {
        int m = languages.size();
        // Convert each user's languages list to a set for quick lookup
        vector<unordered_set<int>> langSets(m);
        for (int i = 0; i < m; i++) {
            for (int lang : languages[i]) langSets[i].insert(lang);
        }

        unordered_set<int> problematicUsers;
        // Find friendship pairs with no common language
        for (auto& f : friendships) {
            int u = f[0] - 1, v = f[1] - 1;
            bool canCommunicate = false;
            for (int lang : langSets[u]) {
                if (langSets[v].count(lang)) {
                    canCommunicate = true;
                    break;
                }
            }
            if (!canCommunicate) {
                problematicUsers.insert(u);
                problematicUsers.insert(v);
            }
        }

        if (problematicUsers.empty()) return 0;

        vector<int> count(n + 1, 0);
        for (int lang = 1; lang <= n; lang++) {
            for (int user : problematicUsers) {
                if (langSets[user].count(lang)) {
                    count[lang]++;
                }
            }
        }

        int maxCount = 0;
        for (int lang = 1; lang <= n; lang++) {
            maxCount = max(maxCount, count[lang]);
        }

        return (int)problematicUsers.size() - maxCount;
    }
};