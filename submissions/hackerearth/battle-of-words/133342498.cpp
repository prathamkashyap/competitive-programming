#include <array>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

void solve() {
    string alice, bob;
    getline(cin, alice);
    getline(cin, bob);

    array<int, 26> diff{};
    for (char ch : alice) {
        if (ch >= 'a' && ch <= 'z') {
            ++diff[ch - 'a'];
        }
    }
    for (char ch : bob) {
        if (ch >= 'a' && ch <= 'z') {
            --diff[ch - 'a'];
        }
    }

    bool alice_left = false;
    bool bob_left = false;
    for (int count : diff) {
        if (count > 0) {
            alice_left = true;
        } else if (count < 0) {
            bob_left = true;
        }
    }

    if (alice_left && !bob_left) {
        cout << "You win some.\n";
    } else if (!alice_left && bob_left) {
        cout << "You lose some.\n";
    } else {
        cout << "You draw some.\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        while (t--) {
            solve();
        }
    }

    return 0;
}
