class Solution {
public:
    vector<int> successfulPairs(vector<int>& spells, vector<int>& potions, long long success) {
        int m = potions.size();
        sort(potions.begin(), potions.end());
        vector<int> res;
        for (int spell : spells) {
            long long need = (success + spell - 1) / spell; // ceil division
            int idx = lower_bound(potions.begin(), potions.end(), need) - potions.begin();
            res.push_back(m - idx);
        }
        return res;
    }
};
