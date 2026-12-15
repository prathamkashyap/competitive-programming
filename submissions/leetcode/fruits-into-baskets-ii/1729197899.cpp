class Solution {
public:
    int numOfUnplacedFruits(vector<int>& fruits, vector<int>& baskets) {
        int unplaced = 0;
        int n = fruits.size();
        int m = baskets.size();

        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                if (fruits[i] <= baskets[j]) {
                    baskets[j] = 0;
                    unplaced -= 1;
                    break;
                }
            }
            unplaced += 1;
        }
        return unplaced;
    }
};