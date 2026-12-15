#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for (int tc = 1; tc <= t; ++tc) {
        int n, p;
        cin >> n >> p;

        string s;
        cin >> s;

        vector<int> score(p + 1, 0);
        vector<bool> played(p + 1, false);
        vector<bool> out(p + 1, false);

        int striker = 1, non = 2, nxt = 3;
        played[1] = played[2] = true;

        for (int i = 0; i < (int)s.size(); ++i) {
            char c = s[i];

            if (c == 'W') {
                out[striker] = true;
                striker = nxt;
                played[nxt] = true;
                ++nxt;
            } else {
                score[striker] += c - '0';

                if (c == '1')
                    swap(striker, non);
            }

            if ((i + 1) % 6 == 0)
                swap(striker, non);
        }

        cout << "Case " << tc << ":\n";

        for (int i = 1; i <= p; ++i) {
            cout << "Player " << i << ": ";

            if (!played[i]) {
                cout << "DNB";
            } else {
                cout << score[i];

                if (!out[i])
                    cout << '*';
            }

            cout << '\n';
        }
    }

    return 0;
}