#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    vector<int> left(n + 1, 0);
    vector<int> right(n + 1, n + 1);
    vector<int> st;
    st.reserve(n);

    for (int i = 1; i <= n; i++) {
        while (!st.empty() && a[st.back()] < a[i])
            st.pop_back();

        if (!st.empty())
            left[i] = st.back();

        st.push_back(i);
    }

    st.clear();

    for (int i = n; i >= 1; i--) {
        while (!st.empty() && a[st.back()] > a[i])
            st.pop_back();

        if (!st.empty())
            right[i] = st.back();

        st.push_back(i);
    }

    vector<int> head(n + 1, -1);
    vector<int> nxt(n + 1, -1);

    for (int j = 1; j <= n; j++) {
        nxt[j] = head[left[j]];
        head[left[j]] = j;
    }

    vector<int> bit(n + 1, 0);

    auto update = [&](int index, int delta) {
        for (int i = index; i <= n; i += i & -i)
            bit[i] += delta;
    };

    auto query = [&](int index) {
        int result = 0;

        for (int i = index; i > 0; i -= i & -i)
            result += bit[i];

        return result;
    };

    for (int j = head[0]; j != -1; j = nxt[j])
        update(j, 1);

    long long answer = 0;

    for (int i = 1; i <= n; i++) {
        answer += query(right[i] - 1) - query(i - 1);

        update(i, -1);

        for (int j = head[i]; j != -1; j = nxt[j])
            update(j, 1);
    }

    cout << answer << '\n';

    return 0;
}
