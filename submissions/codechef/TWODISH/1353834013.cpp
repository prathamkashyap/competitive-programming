#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, A, B, C;
        cin >> N >> A >> B >> C;

        if (min(A + C, B) >= N) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}