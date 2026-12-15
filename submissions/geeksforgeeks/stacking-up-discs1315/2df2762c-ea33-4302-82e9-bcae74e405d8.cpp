class Solution {
public:
    int maxStackHeight(vector<int> &r, vector<int> &h) {
        const int MAX_H = 1000;
        vector<vector<int>> discs(1001);

        for (int i = 0; i < (int)r.size(); i++)
            discs[r[i]].push_back(h[i]);

        vector<int> best(MAX_H + 1, 0);

        for (int radius = 1; radius <= 1000; radius++) {
            if (discs[radius].empty())
                continue;

            vector<int> pref(MAX_H + 1, 0);

            for (int x = 1; x <= MAX_H; x++)
                pref[x] = max(pref[x - 1], best[x]);

            vector<pair<int, int>> updates;

            for (int height : discs[radius]) {
                int value = pref[height - 1] + height;
                updates.push_back({height, value});
            }

            for (auto &[height, value] : updates)
                best[height] = max(best[height], value);
        }

        return *max_element(best.begin(), best.end());
    }
};