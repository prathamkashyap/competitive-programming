#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> avoidFlood(vector<int>& rains) {
        int n = rains.size();
        vector<int> ans(n, -1);
        unordered_map<int, int> lakeDay;
        set<int> dryDays;
        for (int i = 0; i < n; ++i) {
            if (rains[i] == 0) {
                dryDays.insert(i);
                continue;
            }
            if (lakeDay.count(rains[i])) {
                auto it = dryDays.upper_bound(lakeDay[rains[i]]);
                if (it == dryDays.end()) return {};
                ans[*it] = rains[i];
                dryDays.erase(it);
            }
            lakeDay[rains[i]] = i;
            ans[i] = -1;
        }
        for (auto it : dryDays) {
            ans[it] = 1;
        }
        return ans;
    }
};
