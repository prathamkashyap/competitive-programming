class Solution {
public:
    vector<int> freqInRange(vector<int>& arr, vector<vector<int>>& queries) {
        unordered_map<int, vector<int>> pos;

        for (int i = 0; i < (int)arr.size(); i++)
            pos[arr[i]].push_back(i);

        vector<int> ans;
        ans.reserve(queries.size());

        for (const auto& q : queries) {
            int l = q[0], r = q[1], x = q[2];

            auto it = pos.find(x);

            if (it == pos.end()) {
                ans.push_back(0);
                continue;
            }

            const vector<int>& indices = it->second;

            auto left = lower_bound(indices.begin(), indices.end(), l);
            auto right = upper_bound(indices.begin(), indices.end(), r);

            ans.push_back(right - left);
        }

        return ans;
    }
};