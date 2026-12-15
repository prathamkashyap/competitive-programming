class Solution {
public:
    int numWaterBottles(int numBottles, int numExchange) {
        int ans = numBottles;
        while (numBottles >= numExchange) {
            int t = numBottles / numExchange;
            ans += t;
            numBottles = t + numBottles % numExchange;
        }
        return ans;
    }
};
