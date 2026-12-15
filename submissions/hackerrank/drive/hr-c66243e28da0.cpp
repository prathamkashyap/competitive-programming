#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Node {
    int u, cur;
    ll weight, capacity;

    bool operator>(const Node& other) const {
        if (weight != other.weight)
            return weight > other.weight;
        return u > other.u;
    }
};

ll drive(int n, int k, vector<int> d, vector<vector<int>> commuters) {
    vector<ll> latest(n, 0);
    vector<ll> drop(n + 1, 0);

    ll totalArrival = 0;
    ll totalDistance = 0;

    for (int x : d)
        totalDistance += x;

    for (const auto& p : commuters) {
        int t = p[0];
        int s = p[1] - 1;
        int e = p[2] - 1;

        latest[s] = max(latest[s], (ll)t);
        drop[e]++;
        totalArrival += t;
    }

    for (int i = n - 1; i >= 0; i--)
        drop[i] += drop[i + 1];

    ll ans = 0;
    ll lastTime = 0;

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    for (int i = 0; i < n; i++) {
        ans += (drop[i] - drop[i + 1]) * lastTime;

        if (latest[i] > lastTime) {
            if (i > 0) {
                pq.push({
                    i,
                    i,
                    drop[i] - drop[i + 1],
                    latest[i] - lastTime
                });
            }

            lastTime = latest[i];
        }
    }

    ans -= totalArrival;

    if (totalDistance <= k)
        return ans;

    ll remaining = totalDistance - k;

    pq.push({
        n - 1,
        n - 1,
        drop[n - 1],
        LLONG_MAX / 4
    });

    vector<int> parent(n - 1);
    iota(parent.begin(), parent.end(), 0);

    auto find = [&](int x) -> int {
        if (x < 0)
            return -1;

        int root = x;

        while (root != -1 && parent[root] != root)
            root = parent[root];

        while (x != -1 && x != root) {
            int nxt = parent[x];
            parent[x] = root;
            x = nxt;
        }

        return root;
    };

    while (remaining > 0 && !pq.empty()) {
        Node node = pq.top();
        pq.pop();

        int edge = find(node.cur - 1);

        if (edge == -1)
            continue;

        int newCur = edge + 1;
        ll newWeight = drop[newCur] - drop[node.u + 1];

        if (newCur != node.cur || newWeight != node.weight) {
            node.cur = newCur;
            node.weight = newWeight;
            pq.push(node);
            continue;
        }

        ll amount = min({
            remaining,
            node.capacity,
            (ll)d[edge]
        });

        ans += node.weight * amount;

        remaining -= amount;
        node.capacity -= amount;
        d[edge] -= (int)amount;

        if (d[edge] == 0)
            parent[edge] = find(edge - 1);

        if (node.capacity > 0)
            pq.push(node);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> d(n - 1);

    for (int i = 0; i < n - 1; i++)
        cin >> d[i];

    vector<vector<int>> commuters(m, vector<int>(3));

    for (int i = 0; i < m; i++) {
        cin >> commuters[i][0]
            >> commuters[i][1]
            >> commuters[i][2];
    }

    cout << drive(n, k, d, commuters) << '\n';

    return 0;
}
