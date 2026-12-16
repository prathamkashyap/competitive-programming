#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    string start, target;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        start += char('0' + x);
        target += char('1' + i);
    }

    queue<string> q;
    unordered_map<string, int> dist;

    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        string curr = q.front();
        q.pop();

        if (curr == target) {
            cout << dist[curr] << '\n';
            return 0;
        }

        int steps = dist[curr];

        for (int k = 2; k <= n; k++) {
            string next = curr;
            reverse(next.begin(), next.begin() + k);

            if (dist.find(next) == dist.end()) {
                dist[next] = steps + 1;
                q.push(next);
            }
        }
    }

    return 0;
}