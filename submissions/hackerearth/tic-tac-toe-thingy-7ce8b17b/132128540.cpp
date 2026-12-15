#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool win(const vector<string>& a, char c) {
    for (int i = 0; i < 3; ++i) {
        if (a[i][0] == c && a[i][1] == c && a[i][2] == c)
            return true;

        if (a[0][i] == c && a[1][i] == c && a[2][i] == c)
            return true;
    }

    if (a[0][0] == c && a[1][1] == c && a[2][2] == c)
        return true;

    if (a[0][2] == c && a[1][1] == c && a[2][0] == c)
        return true;

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> a(3);

    for (string& s : a)
        cin >> s;

    int x = 0, o = 0, empty = 0;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (a[i][j] == 'X')
                ++x;
            else if (a[i][j] == 'O')
                ++o;
            else
                ++empty;
        }
    }

    bool wx = win(a, 'X');
    bool wo = win(a, 'O');

    if (wx && wo) {
        cout << "Wait, what?\n";
        return 0;
    }

    if (x < o || x > o + 1) {
        cout << "Wait, what?\n";
        return 0;
    }

    if (wx) {
        if (x != o + 1)
            cout << "Wait, what?\n";
        else
            cout << "X won.\n";

        return 0;
    }

    if (wo) {
        if (x != o)
            cout << "Wait, what?\n";
        else
            cout << "O won.\n";

        return 0;
    }

    if (empty == 0) {
        cout << "It's a draw.\n";
        return 0;
    }

    if (x == o)
        cout << "X's turn.\n";
    else
        cout << "O's turn.\n";

    return 0;
}