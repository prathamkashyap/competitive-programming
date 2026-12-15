class Solution {
public:
    int maxTask(vector<int>& h, vector<int>& l) {
        int n = h.size();

        int none = 0;
        int low = 0;
        int high = h[0];

        for (int i = 1; i < n; i++) {
            int newNone = max({none, low, high});
            int newLow = max({none, low, high}) + l[i];
            int newHigh = none + h[i];

            none = newNone;
            low = newLow;
            high = newHigh;
        }

        return max({none, low, high});
    }
};