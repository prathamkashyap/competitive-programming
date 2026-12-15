class Solution {
    using ll = long long;

    vector<ll> segTree;

    ll getLCM(ll a, ll b) {
        if (a == 1) return b;
        if (b == 1) return a;

        ll g = gcd(a, b);
        __int128 result = (__int128)(a / g) * b;

        if (result > LLONG_MAX) {
            return LLONG_MAX;
        }

        return (ll)result;
    }

    void build(int node, int low, int high, vector<int>& arr) {
        if (low == high) {
            segTree[node] = arr[low];
            return;
        }

        int mid = low + (high - low) / 2;

        build(2 * node + 1, low, mid, arr);
        build(2 * node + 2, mid + 1, high, arr);

        segTree[node] = getLCM(
            segTree[2 * node + 1],
            segTree[2 * node + 2]
        );
    }

    void update(int node, int low, int high, int index, int value) {
        if (low == high) {
            segTree[node] = value;
            return;
        }

        int mid = low + (high - low) / 2;

        if (index <= mid) {
            update(2 * node + 1, low, mid, index, value);
        } else {
            update(2 * node + 2, mid + 1, high, index, value);
        }

        segTree[node] = getLCM(
            segTree[2 * node + 1],
            segTree[2 * node + 2]
        );
    }

    ll query(int node, int low, int high, int left, int right) {
        if (right < low || high < left) {
            return 1;
        }

        if (left <= low && high <= right) {
            return segTree[node];
        }

        int mid = low + (high - low) / 2;

        ll lcmLeft = query(
            2 * node + 1, low, mid, left, right
        );

        ll lcmRight = query(
            2 * node + 2, mid + 1, high, left, right
        );

        return getLCM(lcmLeft, lcmRight);
    }

public:
    vector<long long> rangeLCMQuery(vector<int>& arr,
                                    vector<vector<int>>& queries) {
        int n = arr.size();

        segTree.assign(4 * n, 1);

        build(0, 0, n - 1, arr);

        vector<ll> ans;

        for (auto& q : queries) {
            if (q[0] == 1) {
                update(0, 0, n - 1, q[1], q[2]);
            } else {
                ans.push_back(
                    query(0, 0, n - 1, q[1], q[2])
                );
            }
        }

        return ans;
    }
};