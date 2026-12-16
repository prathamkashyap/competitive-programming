#include <iostream>
#include <string>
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

    size_t query_start = url.find('?');
    size_t search_from = (query_start == string::npos) ? 0 : query_start + 1;

    vector<string> keys = {"username", "pwd", "profile", "role", "key"};

    for (const string& key : keys) {
        string token = key + "=";
        size_t pos = url.find(token, search_from);
        string val;

        if (pos != string::npos) {
            size_t val_start = pos + token.size();
            size_t amp_pos = url.find('&', val_start);
            if (amp_pos == string::npos) {
                val = url.substr(val_start);
            } else {
                val = url.substr(val_start, amp_pos - val_start);
            }
        }

        cout << key << ": " << val << '\n';
    }

    return 0;
}