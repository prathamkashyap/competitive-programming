#include <iostream>

using namespace std;

int main() {
    long long D;
    cin >> D;

    long long Oc, Of, Od;
    cin >> Oc >> Of >> Od;

    long long Cs, Cb, Cm, Cd;
    cin >> Cs >> Cb >> Cm >> Cd;

    long long online = Oc;

    if (D > Of) {
        online += (D - Of) * Od;
    }

    long long classic = Cb + (D / Cs) * Cm + D * Cd;

    if (online <= classic) {
        cout << "Online Taxi\n";
    } else {
        cout << "Classic Taxi\n";
    }

    return 0;
}