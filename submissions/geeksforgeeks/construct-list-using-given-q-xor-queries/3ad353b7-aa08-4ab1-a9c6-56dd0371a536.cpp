class Solution {
public:
    vector<int> constructList(vector<vector<int>>& queries) {
        vector<int> ans = {0};
        int xorVal = 0;

        for (auto& q : queries) {
            if (q[0] == 0) {
                ans.push_back(q[1] ^ xorVal);
            } else {
                xorVal ^= q[1];
            }
        }

        for (int& x : ans)
            x ^= xorVal;

        sort(ans.begin(), ans.end());

        return ans;
    }
};