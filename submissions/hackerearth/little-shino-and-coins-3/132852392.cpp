#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    string s;
    cin >> s;

    int n = s.size();

    if (n < k) {
        cout << 0 << '\n';
    } else {
        long long count = 0;

        for (int i = 0; i <= n - k; i++) {
            set<char> st;

            for (int j = i; j < n; j++) {
                st.insert(s[j]);

                if (st.size() == k) {
                    count++;
                } else if (st.size() > k) {
                    break;
                }
            }
        }

        cout << count << '\n';
    }

    return 0;
}