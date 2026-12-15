#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>

using namespace std;
using ll = long long;

struct Radii {
    vector<int> odd, even;
};

Radii manacher(const string& s) {
    int n = (int)s.size();
    vector<int> odd(n), even(n);

    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : min(odd[l + r - i], r - i + 1);

        while (i - k >= 0 && i + k < n &&
               s[i - k] == s[i + k]) {
            ++k;
        }

        odd[i] = k;

        if (i + k - 1 > r) {
            l = i - k + 1;
            r = i + k - 1;
        }
    }

    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r)
                    ? 0
                    : min(even[l + r - i + 1], r - i + 1);

        while (i - k - 1 >= 0 && i + k < n &&
               s[i - k - 1] == s[i + k]) {
            ++k;
        }

        even[i] = k;

        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }

    return {odd, even};
}

ll floorDiv2(ll x) {
    return x >= 0 ? x / 2 : -((-x + 1) / 2);
}

ll ceilDiv2(ll x) {
    return x >= 0 ? (x + 1) / 2 : -((-x) / 2);
}

struct Segment {
    ll intercept;
    int end;
};

vector<int> circularPalindromes(string s) {
    int n = (int)s.size();

    if (n == 0) {
        return {};
    }

    // Every rotation is a length-n window of s + s.
    string doubled = s + s;
    int m = (int)doubled.size();

    Radii rad = manacher(doubled);

    // Slope IDs: 0 means +2, 1 means 0, 2 means -2.
    // Each segment represents y = slope * x + intercept
    // over a range of rotation start positions.
    vector<vector<Segment>> starts[3];

    for (int k = 0; k < 3; ++k) {
        starts[k].resize(n);
    }

    auto addLine = [&](int slope, ll l, ll r, ll b) {
        l = max(0LL, l);
        r = min((ll)n - 1, r);

        if (l <= r) {
            starts[slope][(int)l].push_back(
                {b, (int)r}
            );
        }
    };

    // Odd-length palindromes, centered at character c.
    for (int c = 0; c < m; ++c) {
        int d = rad.odd[c];

        ll lo = max(0LL, (ll)c - n + 1);
        ll hi = min((ll)n - 1, (ll)c);

        if (lo > hi) {
            continue;
        }

        ll cross = floorDiv2(2LL * c - n + 1);

        // Right boundary limits the radius:
        // length = 2 * (i + n - c) - 1.
        addLine(
            0, lo,
            min({hi, cross, (ll)c - n + d}),
            2LL * (n - c) - 1
        );

        // The original palindrome radius is limiting.
        addLine(
            1,
            max(lo, (ll)c - n + d),
            min(hi, (ll)c + 1 - d),
            2LL * d - 1
        );

        // Left boundary limits the radius:
        // length = 2 * (c - i + 1) - 1.
        addLine(
            2,
            max({lo, ceilDiv2(2LL * c - n + 1),
                 (ll)c + 1 - d}),
            hi,
            2LL * c + 1
        );
    }

    // Even-length palindromes, centered between c-1 and c.
    for (int c = 0; c < m; ++c) {
        int d = rad.even[c];

        if (d == 0) {
            continue;
        }

        ll lo = max(0LL, (ll)c - n + 1);
        ll hi = min((ll)n - 1, (ll)c - 1);

        if (lo > hi) {
            continue;
        }

        ll cross = floorDiv2(2LL * c - n);

        // Right boundary limits the radius.
        addLine(
            0, lo,
            min({hi, cross, (ll)c - n + d}),
            2LL * (n - c)
        );

        // The original palindrome radius is limiting.
        addLine(
            1,
            max(lo, (ll)c - n + d),
            min(hi, (ll)c - d),
            2LL * d
        );

        // Left boundary limits the radius.
        addLine(
            2,
            max({lo, ceilDiv2(2LL * c - n),
                 (ll)c - d}),
            hi,
            2LL * c
        );
    }

    vector<priority_queue<pair<ll, int>>> heaps(3);
    vector<int> answer(n, 1);

    // Sweep through all rotation start positions.
    for (int i = 0; i < n; ++i) {
        for (int slope = 0; slope < 3; ++slope) {
            for (const Segment& seg : starts[slope][i]) {
                heaps[slope].push(
                    {seg.intercept, seg.end}
                );
            }

            while (!heaps[slope].empty() &&
                   heaps[slope].top().second < i) {
                heaps[slope].pop();
            }
        }

        ll best = 1;

        if (!heaps[0].empty()) {
            best = max(
                best, 2LL * i + heaps[0].top().first
            );
        }

        if (!heaps[1].empty()) {
            best = max(best, heaps[1].top().first);
        }

        if (!heaps[2].empty()) {
            best = max(
                best, -2LL * i + heaps[2].top().first
            );
        }

        answer[i] = (int)best;
    }

    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;

    cin >> n >> s;

    vector<int> result = circularPalindromes(s);

    for (int value : result) {
        cout << value << '\n';
    }

    return 0;
}
