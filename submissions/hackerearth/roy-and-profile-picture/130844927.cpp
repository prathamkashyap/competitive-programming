#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int L, N;
    cin >> L >> N;

    while (N--) {
        int w, h;
        cin >> w >> h;

        if (w < L || h < L)
            cout << "UPLOAD ANOTHER\n";
        else if (w == h)
            cout << "ACCEPTED\n";
        else
            cout << "CROP IT\n";
    }

    return 0;
}