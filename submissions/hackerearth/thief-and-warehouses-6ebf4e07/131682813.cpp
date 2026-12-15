#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<ll> a(n + 1);

        for (int i = 0; i < n; ++i)
            cin >> a[i];

        stack<int> st;
        ll ans = 0;

        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || a[st.top()] > a[i])) {
                ll h = a[st.top()];
                st.pop();

                ll w = st.empty() ? i : i - st.top() - 1;
                ans = max(ans, h * w);
            }

            st.push(i);
        }

        cout << ans << '\n';
    }

    return 0;
}