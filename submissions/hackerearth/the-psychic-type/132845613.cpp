#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    int s, e;
    cin >> s >> e;

    vector<bool> visited(n + 1, false);

    while (!visited[s]) {
        if (s == e) {
            cout << "Yes\n";
            return 0;
        }

        visited[s] = true;
        s = a[s];
    }

    cout << "No\n";

    return 0;
}