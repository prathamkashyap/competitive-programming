#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m;
vector<vector<int>> a;
int ans;

bool valid(const vector<int>& group) {
    for (int market = 1; market <= 100000; ++market) {
        vector<int> seen;

        for (int i = 0; i < n; ++i) {
            bool has = false;

            for (int x : a[i]) {
                if (x == market) {
                    has = true;
                    break;
                }
            }

            if (has) {
                bool found = false;

                for (int g : seen) {
                    if (g == group[i]) {
                        found = true;
                        break;
                    }
                }

                if (!found)
                    seen.push_back(group[i]);
            }
        }

        if (seen.size() > 2)
            return false;
    }

    return true;
}

void dfs(int idx, vector<int>& group, int groups) {
    if (idx == n) {
        if (valid(group))
            ans = min(ans, n - groups);

        return;
    }

    for (int g = 0; g <= groups; ++g) {
        group[idx] = g;

        if (g == groups)
            dfs(idx + 1, group, groups + 1);
        else
            dfs(idx + 1, group, groups);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    a.resize(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int x;
            cin >> x;
            a[i].push_back(x);
        }
    }

    ans = n;

    vector<int> group(n);

    group[0] = 0;
    dfs(1, group, 1);

    cout << ans << '\n';

    return 0;
}