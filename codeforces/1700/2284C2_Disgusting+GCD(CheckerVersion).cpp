#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int getGcd(int x, int y) {
    while (y != 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    return x;
}

void solve() {
    int a, b;
    cin >> a >> b;

    if (a == b) {
        cout << "0\n\n";
        return;
    }

    if (getGcd(a, b) == 1) {
        cout << "1\n" << (b - a) << '\n';
        return;
    }

    // Check k = 2: find y in (a, b) coprime to both a and b
    for (int y = a + 1; y < b; ++y) {
        if (getGcd(y, a) == 1 && getGcd(y, b) == 1) {
            cout << "2\n" << (y - a) << ' ' << (b - y) << '\n';
            return;
        }
    }

    // k >= 3: guaranteed b <= 2 * a <= 2e5 with no prime in (a, b), so b - a <= 86
    int len = b - a + 1;
    vector<int> parent(len, -1);
    vector<int> unvis;
    unvis.reserve(len - 2);
    for (int i = 1; i < len - 1; ++i) {
        unvis.push_back(i);
    }

    queue<int> q;
    parent[0] = 0;
    q.push(0);

    bool found = false;
    while (!q.empty() && !found) {
        int u = q.front();
        q.pop();
        int val_u = a + u;

        int write = 0;
        for (int v : unvis) {
            if (v > u && getGcd(val_u, a + v) == 1) {
                parent[v] = u;
                if (u > 0 && getGcd(a + v, b) == 1) {
                    parent[len - 1] = v;
                    found = true;
                    break;
                }
                q.push(v);
            } else {
                unvis[write++] = v;
            }
        }
        unvis.resize(write);
    }

    vector<int> steps;
    int curr = len - 1;
    while (curr != 0) {
        int prev = parent[curr];
        steps.push_back(curr - prev);
        curr = prev;
    }
    reverse(steps.begin(), steps.end());

    cout << steps.size() << '\n';
    for (size_t i = 0; i < steps.size(); ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << steps[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
