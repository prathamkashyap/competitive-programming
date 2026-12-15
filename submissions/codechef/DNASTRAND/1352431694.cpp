#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        string S;

        cin >> N >> S;

        for (char &c : S) {
            if (c == 'A') {
                c = 'T';
            } else if (c == 'T') {
                c = 'A';
            } else if (c == 'C') {
                c = 'G';
            } else {
                c = 'C';
            }
        }

        cout << S << '\n';
    }

    return 0;
}