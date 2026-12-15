class Solution {
public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<pair<int, int>> ord;
        for (int i=0; i<n; i++) {
            ord.push_back({nums[i], i});
        }

    sort(ord.begin(), ord.end());

    vector<int> pos(n);

    for (int i=0; i<n; i++) {
        pos[ord[i].second] = i;
    }

    vector<int> nxt(n);

    int r = 0;
    for (int l=0; l<n; l++) {
        while (r+1 < n && ord[r+1].first - ord[l].first <= maxDiff) {
            r++;
        }
        nxt[l] = r;
    }

    const int LOG = 18;
    vector<vector<int>> up(LOG, vector<int>(n));

    for (int i=0; i<n; i++) {
        up[0][i] = nxt[i];
    }

    for (int k=1; k<LOG; k++) {
        for (int i=0; i<n; i++) {
            up[k][i] = up[k-1][up[k-1][i]];
        }
    }

    vector<int> ans;
    for (auto &q : queries) {

            int a = pos[q[0]];
            int b = pos[q[1]];

            if (a > b)
                swap(a, b);

            if (a == b) {
                ans.push_back(0);
                continue;
            }

            if (nxt[a] == a) {
                ans.push_back(-1);
                continue;
            }

            int cur = a;
            int jump = 0;

            for (int k = LOG - 1; k >= 0; k--) {
                if (up[k][cur] < b) {
                    cur = up[k][cur];
                    jump += (1 << k);
                }
            }

            if (nxt[cur] < b)
                ans.push_back(-1);
            else
                ans.push_back(jump + 1);
        }

        return ans;

    }
};