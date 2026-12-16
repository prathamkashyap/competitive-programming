#include <iostream>
#include <queue>
#include <vector>
#include <functional>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) {
        return 0;
    }

    // Min-heap for the largest floor(n / 3) elements
    priority_queue<int, vector<int>, greater<int>> topK;
    // Max-heap for the remaining smaller elements
    priority_queue<int> rest;

    int n = 0;

    for (int i = 0; i < N; ++i) {
        int type;
        cin >> type;

        if (type == 1) {
            int p;
            cin >> p;
            ++n;
            int target_k = n / 3;

            if (!topK.empty() && p > topK.top()) {
                rest.push(topK.top());
                topK.pop();
                topK.push(p);
            } else {
                rest.push(p);
            }

            while (static_cast<int>(topK.size()) < target_k) {
                topK.push(rest.top());
                rest.pop();
            }
        } else {
            if (n < 3) {
                cout << "Not enough enemies\n";
            } else {
                cout << topK.top() << '\n';
            }
        }
    }

    return 0;
}