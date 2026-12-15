#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int N = 1000000;

/*
    These boundaries are specific to N = 1,000,000.
    They partition positions according to the behavior of
    the popcount-based jumps in the original Update().
*/
const int special[5] = {
    1,
    983041,
    999425,
    999937,
    1000001
};

const int bouncedAt[4] = {
    48576,
    15808,
    448,
    64
};

vector<ll> bit(N + 1, 0);

/*
    Fenwick-like update used by the optimized solution.

    Unlike a normal BIT point update, the value stored at each
    Fenwick ancestor increases by the original increment.
*/
void update(int pos, ll value) {
    ll add = value;

    while (pos <= N) {
        bit[pos] += value;
        value += add;
        pos += pos & -pos;
    }
}

ll read(int pos) {
    ll result = 0;

    while (pos > 0) {
        result += bit[pos];
        pos -= pos & -pos;
    }

    return result;
}

void applyUpdate(int pos, int M, int plus) {
    int where = 0;
    int counter[4] = {0, 0, 0, 0};

    for (int i = 1; i <= 50; i++) {
        update(pos, M);

        if (pos >= special[where] && pos < special[where + 1]) {
            counter[where]++;
        } else {
            while (true) {
                where++;

                if (where == 4)
                    where = 0;

                if (pos >= special[where] &&
                    pos < special[where + 1]) {

                    counter[where]++;
                    break;
                }
            }
        }

        pos += plus;

        if (pos > N)
            pos -= N;
    }

    /*
        Correct for the compressed boundary transitions.
    */
    for (int i = 0; i < 4; i++) {
        if (counter[i] != 0) {
            update(
                bouncedAt[i],
                1LL * M * counter[i]
            );
        }
    }

    /*
        Remaining 1000-step contribution.
        (1000 - 2) * 50 = 49900
    */
    update(
        bouncedAt[0],
        1LL * M * 49900
    );
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    while (Q--) {
        char type;
        int x, y;

        cin >> type >> x >> y;

        if (type == 'U') {
            int plus;
            cin >> plus;

            applyUpdate(x, y, plus);
        } else {
            cout << read(y) - read(x - 1) << '\n';
        }
    }

    return 0;
}
