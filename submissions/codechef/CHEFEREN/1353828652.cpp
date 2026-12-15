#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, A, B;
        cin >> N >> A >> B;

        int evenEpisodes = N / 2;
        int oddEpisodes = (N + 1) / 2;

        int total = evenEpisodes * A + oddEpisodes * B;

        cout << total << '\n';
    }

    return 0;
}