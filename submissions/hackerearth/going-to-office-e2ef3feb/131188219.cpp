#include <iostream>

using namespace std;

int main() {
    long long D;
    cin >> D;

    long long A, B, C;
    cin >> A >> B >> C;

    long long P, Q, R, S;
    cin >> P >> Q >> R >> S;

    long long online;

    if (D <= B) {
        online = A;
    } else {
        online = A + (D - B) * C;
    }

    long long time = (D + S - 1) / S;
    long long classic = P + time * Q + D * R;

    if (online <= classic) {
        cout << "Online Taxi\n";
    } else {
        cout << "Classic Taxi\n";
    }

    return 0;
}