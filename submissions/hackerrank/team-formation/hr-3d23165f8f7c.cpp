#include <algorithm>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int teamFormation(vector<long long>& skills) {
    int n = static_cast<int>(skills.size());
    if (n == 0) {
        return 0;
    }

    sort(skills.begin(), skills.end());

    int min_team_size = INT_MAX;
    vector<int> active; // Sorted ascending lengths of teams ending at prev_val
    long long prev_val = 0;
    bool has_prev = false;

    int i = 0;
    while (i < n) {
        long long val = skills[i];
        int freq = 0;
        while (i < n && skills[i] == val) {
            ++freq;
            ++i;
        }

        if (!has_prev || val != prev_val + 1) {
            if (!active.empty()) {
                min_team_size = min(min_team_size, active.front());
            }
            active.assign(freq, 1);
        } else {
            int k = static_cast<int>(active.size());
            vector<int> next_active;
            next_active.reserve(freq);

            if (freq >= k) {
                next_active.insert(next_active.end(), freq - k, 1);
                for (int len : active) {
                    next_active.push_back(len + 1);
                }
            } else {
                for (int j = 0; j < freq; ++j) {
                    next_active.push_back(active[j] + 1);
                }
                min_team_size = min(min_team_size, active[freq]);
            }

            active = move(next_active);
        }

        prev_val = val;
        has_prev = true;
    }

    if (!active.empty()) {
        min_team_size = min(min_team_size, active.front());
    }

    return min_team_size;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            int n;
            cin >> n;
            vector<long long> skills(n);
            for (int i = 0; i < n; ++i) {
                cin >> skills[i];
            }
            cout << teamFormation(skills) << '\n';
        }
    }

    return 0;
}
