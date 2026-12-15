#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

using ll = long long;

struct Contestant {
    string name;
    ll score, time;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    unordered_map<string, pair<ll, ll>> mp;

    for (int i = 0; i < n; ++i) {
        string s;
        ll t;
        cin >> s >> t;

        mp[s].first += 100;
        mp[s].second += t;
    }

    vector<Contestant> a;

    for (const auto& [s, p] : mp)
        a.push_back({s, p.first, p.second});

    sort(a.begin(), a.end(), [](const Contestant& x,
                                const Contestant& y) {
        if (x.score != y.score)
            return x.score > y.score;

        if (x.time != y.time)
            return x.time < y.time;

        return x.name < y.name;
    });

    for (int i = 0; i < (int)a.size(); ++i)
        cout << i + 1 << ' ' << a[i].name << '\n';

    return 0;
}