class Solution {
public:
    int goodIndices(vector<int>& arr) {
        int n = arr.size();
        vector<int> state(n, 0);
        // 0 = unvisited, 1 = visiting, 2 = bad, 3 = good

        vector<int> path;

        for (int i = 0; i < n; i++) {
            if (state[i] != 0)
                continue;

            path.clear();
            int cur = i;

            while (cur >= 0 && cur < n && state[cur] == 0) {
                state[cur] = 1;
                path.push_back(cur);
                cur += arr[cur];
            }

            int result;

            if (cur < 0 || cur >= n)
                result = 3;
            else if (state[cur] == 1)
                result = 2;
            else
                result = state[cur];

            for (int idx : path)
                state[idx] = result;
        }

        int ans = 0;

        for (int x : state) {
            if (x == 3)
                ans++;
        }

        return ans;
    }
};