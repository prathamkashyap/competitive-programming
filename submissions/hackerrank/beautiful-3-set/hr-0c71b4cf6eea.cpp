#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> check(int s, int n) {
    for (int p = 0; p < 2; p++) {
        vector<bool> used(n + 1, false);
        vector<vector<int>> ans(s + 1);

        bool ok = true;
        int j = s;

        for (int i = 0; i < 2; i++) {
            int y = (i + p) % 2;

            while (y <= s && j >= 0) {
                int z = n - j - y;

                if (z < 0 || used[z]) {
                    ok = false;
                    break;
                }

                used[z] = true;
                ans[j] = {j, y, z};

                y += 2;
                j--;
            }

            if (!ok) {
                break;
            }
        }

        if (ok) {
            return ans;
        }
    }

    return {};
}

int main() {
    int n;
    cin >> n;

    vector<vector<int>> ans;

    for (int i = 1; i <= n; i++) {
        vector<vector<int>> temp = check(i, n);

        if (!temp.empty()) {
            ans = temp;
        }
    }

    cout << ans.size() << '\n';

    for (const auto& triple : ans) {
        cout << triple[0] << ' '
             << triple[1] << ' '
             << triple[2] << '\n';
    }

    return 0;
}
