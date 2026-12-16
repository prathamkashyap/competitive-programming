#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string url;
    if (!getline(cin, url)) {
        return 0;
    }
    if (!url.empty() && url.back() == '\r') {
        url.pop_back();
    }

    size_t q_pos = url.find('?');
    if (q_pos == string::npos) {
        return 0;
    }

    const vector<string> keys = {"username", "pwd", "profile", "role", "key"};
    vector<pair<size_t, string>> markers;

    for (const string& k : keys) {
        string first_pat = k + "=";
        if (url.compare(q_pos + 1, first_pat.size(), first_pat) == 0) {
            markers.push_back({q_pos + 1, k});
        }

        string next_pat = "&" + k + "=";
        size_t pos = url.find(next_pat, q_pos + 1);
        while (pos != string::npos) {
            markers.push_back({pos + 1, k});
            pos = url.find(next_pat, pos + 1);
        }
    }

    sort(markers.begin(), markers.end());

    map<string, string> ans;
    for (size_t i = 0; i < markers.size(); ++i) {
        size_t val_start = markers[i].first + markers[i].second.size() + 1;
        size_t val_end = (i + 1 < markers.size()) ? (markers[i + 1].first - 1) : url.size();
        ans[markers[i].second] = url.substr(val_start, val_end - val_start);
    }

    for (const string& k : keys) {
        cout << k << ": " << ans[k] << '\n';
    }

    return 0;
}
