#include <iostream>
#include <vector>
#include <set>

using namespace std;

long long minUpdates(int n, const vector<int>& a, int k) {
    if (n & 1)
        return -1;

    set<int> s(a.begin(), a.end());

    int oddNeed = n / 2;
    int evenNeed = n / 2;

    int oddAvail = (k + 1) / 2;
    int evenAvail = k / 2;

    for (int x : s) {
        if (x & 1) {
            oddNeed--;

            if (x <= k)
                oddAvail--;
        } else {
            evenNeed--;

            if (x <= k)
                evenAvail--;
        }
    }

    int oddAdd = max(0, oddNeed);
    int evenAdd = max(0, evenNeed);

    if (oddAdd <= oddAvail && evenAdd <= evenAvail)
        return oddAdd + evenAdd;

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        cin >> n;

        vector<int> a(n);

        for (int& x : a)
            cin >> x;

        cin >> k;

        cout << minUpdates(n, a, k) << '\n';
    }

    return 0;
}