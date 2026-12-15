#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

struct Ship {
    long long y;
    long long frequency;
};

struct Query {
    int left;
    int right;
    int index;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, velocity;
    cin >> n >> q >> velocity;

    vector<Ship> ships(n);
    vector<long long> frequencies;
    frequencies.reserve(n);

    for (int i = 0; i < n; i++) {
        long long x, y, f;
        cin >> x >> y >> f;

        ships[i] = {y, f};
        frequencies.push_back(f);
    }

    sort(ships.begin(), ships.end(), [](const Ship& a, const Ship& b) {
        return a.y < b.y;
    });

    sort(frequencies.begin(), frequencies.end());
    frequencies.erase(
        unique(frequencies.begin(), frequencies.end()),
        frequencies.end()
    );

    vector<int> compressed(n);

    for (int i = 0; i < n; i++) {
        compressed[i] = lower_bound(
            frequencies.begin(),
            frequencies.end(),
            ships[i].frequency
        ) - frequencies.begin();
    }

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        long long yu, yd, t;
        cin >> yu >> yd >> t;

        int left = lower_bound(
            ships.begin(), ships.end(), yd,
            [](const Ship& ship, long long value) {
                return ship.y < value;
            }
        ) - ships.begin();

        int right = upper_bound(
            ships.begin(), ships.end(), yu,
            [](long long value, const Ship& ship) {
                return value < ship.y;
            }
        ) - ships.begin();

        queries[i] = {left, right, i};
    }

    int blockSize = max(1, (int)sqrt(n));

    sort(queries.begin(), queries.end(), [blockSize](const Query& a, const Query& b) {
        int blockA = a.left / blockSize;
        int blockB = b.left / blockSize;

        if (blockA != blockB)
            return blockA < blockB;

        if (blockA & 1)
            return a.right > b.right;

        return a.right < b.right;
    });

    vector<int> count(frequencies.size(), 0);
    vector<int> countOfCount(n + 1, 0);
    vector<int> answer(q);

    int currentLeft = 0;
    int currentRight = 0;
    int maxCount = 0;

    auto add = [&](int index) {
        int f = compressed[index];
        int oldCount = count[f];

        if (oldCount > 0)
            countOfCount[oldCount]--;

        count[f]++;
        countOfCount[oldCount + 1]++;

        maxCount = max(maxCount, oldCount + 1);
    };

    auto remove = [&](int index) {
        int f = compressed[index];
        int oldCount = count[f];

        countOfCount[oldCount]--;
        count[f]--;

        if (count[f] > 0)
            countOfCount[count[f]]++;

        while (maxCount > 0 && countOfCount[maxCount] == 0)
            maxCount--;
    };

    for (const Query& query : queries) {
        while (currentLeft > query.left)
            add(--currentLeft);

        while (currentRight < query.right)
            add(currentRight++);

        while (currentLeft < query.left)
            remove(currentLeft++);

        while (currentRight > query.right)
            remove(--currentRight);

        answer[query.index] = maxCount;
    }

    for (int result : answer)
        cout << result << '\n';

    return 0;
}
