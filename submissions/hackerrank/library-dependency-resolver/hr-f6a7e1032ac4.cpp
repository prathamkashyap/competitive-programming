#include <bits/stdc++.h>

using namespace std;

bool canCompile(const vector<string>& libraries, const vector<int>& dependency) {
    int n = libraries.size();

    vector<int> state(n, 0);

    function<bool(int)> dfs = [&](int u) -> bool {
        if (state[u] == 1)
            return false;

        if (state[u] == 2)
            return true;

        state[u] = 1;

        int v = dependency[u];

        if (v != -1) {
            if (v < 0 || v >= n)
                return false;

            if (!dfs(v))
                return false;
        }

        state[u] = 2;
        return true;
    };

    for (int i = 0; i < n; i++) {
        if (state[i] == 0) {
            if (!dfs(i))
                return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> libraries(n);
    for (int i = 0; i < n; i++)
        cin >> libraries[i];

    vector<int> dependency(n);
    for (int i = 0; i < n; i++)
        cin >> dependency[i];

    cout << (canCompile(libraries, dependency) ? "true" : "false") << '\n';

    return 0;
}
