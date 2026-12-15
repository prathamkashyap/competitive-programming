#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        int eligible = 0;

        for (int i = 0; i < N; i++) {
            int age;
            cin >> age;

            if (age >= 10 && age <= 60) {
                eligible++;
            }
        }

        cout << eligible << '\n';
    }

    return 0;
}