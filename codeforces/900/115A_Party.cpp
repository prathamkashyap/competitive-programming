#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
    }

    int max_groups = 0;

    for (int i = 1; i <= n; ++i) {
        int depth = 0;
        int curr = i;
        while (curr != -1) {
            depth++;
            curr = p[curr];
        }
        max_groups = max(max_groups, depth);
    }

    cout << max_groups << "\n";

    return 0;
}
