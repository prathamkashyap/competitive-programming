class Solution {
public:
    bool checkElements(int start, int end, vector<int> &arr) {
        vector<bool> present(end - start + 1, false);

        for (int x : arr) {
            if (x >= start && x <= end)
                present[x - start] = true;
        }

        for (bool found : present) {
            if (!found)
                return false;
        }

        return true;
    }
};