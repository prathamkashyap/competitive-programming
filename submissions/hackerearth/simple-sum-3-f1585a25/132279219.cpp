#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const int B = 14;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);

    for (int &x : a)
        cin >> x;

    vector<int> left(n), right(n), st;

    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.back()] <= a[i])
            st.pop_back();

        left[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }

    st.clear();

    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && a[st.back()] < a[i])
            st.pop_back();

        right[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }

    vector<vector<int>> pref(B, vector<int>(n + 1, 0));

    for (int b = 0; b < B; ++b) {
        for (int i = 0; i < n; ++i) {
            pref[b][i + 1] = pref[b][i] + ((a[i] >> b) & 1);
        }
    }

    ll ans = 0;

    for (int i = 0; i < n; ++i) {
        ll l = i - left[i];
        ll r = right[i] - i;
        ll pairs = l * r;
        ll sum = 0;

        for (int b = 0; b < B; ++b) {
            ll onesL = pref[b][i + 1] - pref[b][left[i] + 1];
            ll onesR = pref[b][right[i]] - pref[b][i];

            ll zeroL = l - onesL;
            ll zeroR = r - onesR;

            sum += (1LL << b) * (pairs - zeroL * zeroR);
        }

        ans += 1LL * a[i] * sum;
    }

    cout << ans << '\n';

    return 0;
}