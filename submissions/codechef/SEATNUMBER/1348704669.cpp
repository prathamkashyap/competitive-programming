#include <iostream>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        string deck;
        string type;

        if (N <= 15) {
            deck = "Lower";
        } else {
            deck = "Upper";
        }

        int position = N % 15;

        if (position >= 11 || position == 0) {
            type = "Single";
        } else {
            type = "Double";
        }

        cout << deck << " " << type << '\n';
    }

    return 0;
}