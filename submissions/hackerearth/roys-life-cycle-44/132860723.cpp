#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int maxDaily = 0;
    int maxOverall = 0;
    int currentStreak = 0;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        int dailyStreak = 0;
        int dailyMax = 0;

        for (char c : s) {
            if (c == 'C') {
                dailyStreak++;
                currentStreak++;

                dailyMax = max(dailyMax, dailyStreak);
                maxOverall = max(maxOverall, currentStreak);
            } else {
                dailyStreak = 0;
                currentStreak = 0;
            }
        }

        maxDaily = max(maxDaily, dailyMax);
    }

    cout << maxDaily << " " << maxOverall << '\n';

    return 0;
}