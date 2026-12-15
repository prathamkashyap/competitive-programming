#include <bits/stdc++.h>
using namespace std;

long long journeyToMoon(int n, vector<vector<int>> astronaut) {
    vector<vector<int>> adj(n);

    for (const auto& p : astronaut) {
        adj[p[0]].push_back(p[1]);
        adj[p[1]].push_back(p[0]);
    }

    vector<bool> visited(n, false);
    vector<long long> sizes;

    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            continue;
        }

        long long componentSize = 0;
        stack<int> st;

        st.push(i);
        visited[i] = true;

        while (!st.empty()) {
            int u = st.top();
            st.pop();

            componentSize++;

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    st.push(v);
                }
            }
        }

        sizes.push_back(componentSize);
    }

    long long remaining = n;
    long long ans = 0;

    for (long long size : sizes) {
        remaining -= size;
        ans += size * remaining;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    cin >> n >> p;

    vector<vector<int>> astronaut(p, vector<int>(2));

    for (int i = 0; i < p; i++) {
        cin >> astronaut[i][0] >> astronaut[i][1];
    }

    long long result = journeyToMoon(n, astronaut);

    cout << result << '\n';

    return 0;
}
