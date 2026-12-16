#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

using ll = long long;

struct Student {
    string id;
    int ds, gt, os;
    ll sum;
};

void solve() {
    int n;
    cin >> n;

    vector<Student> s(n);

    for (auto &x : s) {
        cin >> x.id >> x.ds >> x.gt >> x.os;
        x.sum = 1LL * x.ds + x.gt + x.os;
    }

    vector<int> grand(n), ds(n), gt(n), os(n), rank(n);

    for (int i = 0; i < n; ++i)
        grand[i] = ds[i] = gt[i] = os[i] = i;

    sort(grand.begin(), grand.end(), [&](int i, int j) {
        if (s[i].sum != s[j].sum)
            return s[i].sum > s[j].sum;
        if (s[i].ds != s[j].ds)
            return s[i].ds > s[j].ds;
        if (s[i].gt != s[j].gt)
            return s[i].gt > s[j].gt;
        if (s[i].os != s[j].os)
            return s[i].os > s[j].os;
        return s[i].id < s[j].id;
    });

    for (int i = 0; i < n; ++i)
        rank[grand[i]] = i;

    sort(ds.begin(), ds.end(), [&](int i, int j) {
        if (s[i].ds != s[j].ds)
            return s[i].ds > s[j].ds;
        return rank[i] < rank[j];
    });

    sort(gt.begin(), gt.end(), [&](int i, int j) {
        if (s[i].gt != s[j].gt)
            return s[i].gt > s[j].gt;
        return rank[i] < rank[j];
    });

    sort(os.begin(), os.end(), [&](int i, int j) {
        if (s[i].os != s[j].os)
            return s[i].os > s[j].os;
        return rank[i] < rank[j];
    });

    int q;
    cin >> q;

    while (q--) {
        int a, b;
        cin >> a >> b;

        if (a == 1)
            cout << s[grand[b - 1]].id << '\n';
        else if (a == 2)
            cout << s[ds[b - 1]].id << '\n';
        else if (a == 3)
            cout << s[gt[b - 1]].id << '\n';
        else
            cout << s[os[b - 1]].id << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}