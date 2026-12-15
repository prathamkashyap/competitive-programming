#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<vector<int>> sequences(N);
    int maxValue = 0;

    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;

        sequences[i].resize(K);

        for (int j = 0; j < K; ++j) {
            cin >> sequences[i][j];
            maxValue = max(maxValue, sequences[i][j]);
        }
    }

    vector<vector<int>> graph(maxValue + 1);
    vector<int> indegree(maxValue + 1, 0);
    vector<bool> present(maxValue + 1, false);

    for (const auto& sequence : sequences) {
        for (int x : sequence) {
            present[x] = true;
        }

        for (int i = 1; i < static_cast<int>(sequence.size()); ++i) {
            int u = sequence[i - 1];
            int v = sequence[i];

            graph[u].push_back(v);
            ++indegree[v];
        }
    }

    priority_queue<int, vector<int>, greater<int>> ready;

    for (int x = 1; x <= maxValue; ++x) {
        if (present[x] && indegree[x] == 0) {
            ready.push(x);
        }
    }

    vector<int> answer;

    while (!ready.empty()) {
        int u = ready.top();
        ready.pop();

        answer.push_back(u);

        for (int v : graph[u]) {
            --indegree[v];

            if (indegree[v] == 0) {
                ready.push(v);
            }
        }
    }

    for (int i = 0; i < static_cast<int>(answer.size()); ++i) {
        if (i > 0) {
            cout << ' ';
        }

        cout << answer[i];
    }

    cout << '\n';

    return 0;
}
