#include <vector>
#include <deque>

using namespace std;

class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        long long ans = 0;
        long long cost = 0;
        int j = n - 1;
        // pair: {ceiling_value, count}
        deque<pair<long long, int>> dq;

        for (int i = n - 1; i >= 0; --i) {
            long long curr = nums[i];
            int cnt = 1;

            while (!dq.empty() && dq.front().first < curr) {
                auto [val, c] = dq.front();
                dq.pop_front();
                cost += (curr - val) * c;
                cnt += c;
            }
            dq.push_front({curr, cnt});

            while (cost > k) {
                cost -= dq.back().first - nums[j];
                if (--dq.back().second == 0) {
                    dq.pop_back();
                }
                --j;
            }

            ans += (j - i + 1);
        }

        return ans;
    }
};