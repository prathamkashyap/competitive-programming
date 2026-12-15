#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int total = 2 * n - 1;
    vector<int> input(total);

    map<int, int> freq;

    for (int i = 0; i < total; i++) {
        cin >> input[i];
        freq[input[i]]++;
    }

    // n is guaranteed to be a power of 2.
    int levels = 0;
    int x = n;

    while (x > 1) {
        x >>= 1;
        levels++;
    }

    // levelCount[c] = number of distinct values occurring c times.
    vector<int> levelCount(levels + 2, 0);

    // Group values by their frequency.
    vector<vector<int>> values(levels + 2);

    for (auto &[value, cnt] : freq) {
        if (cnt < 1 || cnt > levels + 1) {
            cout << "NO\n";
            return 0;
        }

        levelCount[cnt]++;
        values[cnt].push_back(value);
    }

    // For c = 1 .. levels:
    // number of values occurring c times must be 2^(levels-c).
    for (int c = 1; c <= levels; c++) {
        int expected = 1 << (levels - c);

        if (levelCount[c] != expected) {
            cout << "NO\n";
            return 0;
        }
    }

    // The minimum value must occur levels + 1 times.
    if (levelCount[levels + 1] != 1) {
        cout << "NO\n";
        return 0;
    }

    /*
     * values[c] contains all values whose frequency in the
     * segment tree is exactly c.
     *
     * Start with the value occurring levels+1 times (root).
     */
    vector<int> current = values[levels + 1];
    vector<int> answer = current;

    /*
     * At every level:
     *
     * current = values already constructed at the previous level
     * nextValues = values whose frequency is one smaller
     *
     * For each x in current, choose the smallest unused value
     * strictly greater than x.
     *
     * Output pair:
     *     x, chosen
     *
     * This corresponds to expanding every segment-tree node into
     * its two children.
     */
    for (int c = levels; c >= 1; c--) {
        multiset<int> available(
            values[c].begin(),
            values[c].end()
        );

        vector<int> next;

        for (int x : current) {
            auto it = available.upper_bound(x);

            if (it == available.end()) {
                cout << "NO\n";
                return 0;
            }

            int child = *it;
            available.erase(it);

            next.push_back(x);
            next.push_back(child);

            answer.push_back(x);
            answer.push_back(child);
        }

        if (!available.empty()) {
            cout << "NO\n";
            return 0;
        }

        current = next;
    }

    if ((int)answer.size() != total) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";

    for (int i = 0; i < total; i++) {
        if (i)
            cout << ' ';
        cout << answer[i];
    }

    cout << '\n';

    return 0;
}
