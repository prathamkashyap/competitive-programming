#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 200005;
const int KSUM = 870;

int n;
int a[MAXN];
int prefixSum[MAXN];

struct SparseTable {
    int table[MAXN][19];
    int lg[MAXN];

    void build() {
        int size = n + 1;
        int p = -1;

        for (int i = 0; i < size; i++) {
            if ((i & (i + 1)) == 0)
                p++;

            table[i][0] = i;
            lg[i + 1] = p;
        }

        for (int j = 1; (1 << j) <= size; j++) {
            for (int i = 0; i + (1 << j) <= size; i++) {
                int x = table[i][j - 1];
                int y = table[i + (1 << (j - 1))][j - 1];

                table[i][j] =
                    prefixSum[x] >= prefixSum[y] ? x : y;
            }
        }
    }

    int query(int l, int r) {
        if (l > r)
            return -1;

        int len = r - l + 1;
        int k = lg[len];

        int x = table[l][k];
        int y = table[r - (1 << k) + 1][k];

        return prefixSum[x] >= prefixSum[y] ? x : y;
    }
};

SparseTable st;

/*
 * For a fixed right endpoint, maintain for every possible
 * maximum-sum increasing subsequence sum j the earliest index
 * from which such a subsequence can start.
 */
vector<int> updateSSI(const vector<int>& v, int index) {
    vector<int> res(v);

    for (int j = KSUM - 41; j > 0; --j) {
        res[j + a[index]] = min(
            v[j + a[index]],
            v[j]
        );
    }

    return res;
}

void minimize(vector<int>& a, const vector<int>& b) {
    for (int i = 1; i < KSUM; i++)
        a[i] = min(a[i], b[i]);
}

void updateAnswer(
    int left,
    const vector<int>& sequenceSums,
    int& best,
    int& count,
    int& minLength
) {
    int right = n + 1;

    for (int sum = KSUM - 1; sum > 0; sum--) {
        if (sequenceSums[sum] >= right)
            continue;

        int r = st.query(sequenceSums[sum], right - 1);

        right = sequenceSums[sum];

        int value =
            prefixSum[r] -
            prefixSum[left - 1] -
            sum;

        int length = r - left + 1;

        if (value > best) {
            best = value;
            count = 1;
            minLength = length;
        }
        else if (value == best) {
            if (length < minLength) {
                minLength = length;
                count = 1;
            }
            else if (length == minLength) {
                count++;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        prefixSum[i] = prefixSum[i - 1] + a[i];
    }

    st.build();

    vector<int> current(KSUM, n + 1);

    vector<int> sequenceSums[42];

    for (int x = 1; x <= 41; x++)
        sequenceSums[x].assign(KSUM, n + 1);

    int lastPosition[42];

    for (int x = 0; x < 42; x++)
        lastPosition[x] = n + 1;

    int best = 0;
    int count = 0;
    int minLength = n + 1;

    /*
     * Process possible elements that belong to a strictly
     * increasing subsequence.
     */
    for (int i = n; i >= 1; i--) {
        if (a[i] <= 0)
            continue;

        // A subsequence consisting only of a[i].
        fill(
            sequenceSums[a[i]].begin(),
            sequenceSums[a[i]].end(),
            n + 1
        );

        sequenceSums[a[i]][a[i]] = i;

        int right = n + 1;

        /*
         * Prepend larger values to create strictly increasing
         * subsequences.
         */
        for (int value = a[i] + 1; value <= 40; value++) {
            if (lastPosition[value] >= right)
                continue;

            vector<int> tmp =
                updateSSI(sequenceSums[value], i);

            minimize(sequenceSums[a[i]], tmp);

            right = lastPosition[value];
        }

        lastPosition[a[i]] = i;

        minimize(current, sequenceSums[a[i]]);

        updateAnswer(
            i,
            current,
            best,
            count,
            minLength
        );
    }

    /*
     * If goodness is zero, every single-element subarray is
     * optimal and has minimum length 1.
     */
    if (best == 0)
        count = n;

    cout << best << ' ' << count << '\n';

    return 0;
}
