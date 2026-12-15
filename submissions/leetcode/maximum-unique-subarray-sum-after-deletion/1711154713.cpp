#include <vector>
#include <unordered_set>
#include <numeric>
using namespace std;

class Solution {
public:
    int maxSum(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        if (mx <= 0) return mx;
        unordered_set<int> seen(nums.begin(), nums.end());
        int sum = 0;
        for (int num : seen) sum += max(0, num);
        return sum;
    }
};
