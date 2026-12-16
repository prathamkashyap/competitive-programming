#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    multiset<long long> st;
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        st.insert(x);
        sum += x;
    }

    vector<long long> ans(n);
    ans[0] = sum;

    for (int k = 1; k < n; k++) {
        long long mn = *st.begin();
        st.erase(st.begin());

        auto it = prev(st.end());
        long long mx = *it;
        st.erase(it);

        long long diff = mx - mn;

        st.insert(diff);
        sum -= 2LL * mn;

        ans[k] = sum;
    }

    while (q--) {
        int k;
        cin >> k;
        cout << ans[k] << '\n';
    }

    return 0;
}