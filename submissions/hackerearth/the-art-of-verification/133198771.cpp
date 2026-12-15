#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line, url;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        url += line;
    }

    if (url.empty()) {
        return 0;
    }

    size_t q_pos = url.find('?');
    string query = (q_pos == string::npos) ? "" : url.substr(q_pos + 1);

    map<string, string> params;
    size_t start = 0;
    while (start <= query.size()) {
        size_t amp = query.find('&', start);
        string token = (amp == string::npos)
                           ? query.substr(start)
                           : query.substr(start, amp - start);

        if (!token.empty()) {
            size_t eq = token.find('=');
            if (eq != string::npos) {
                string key = token.substr(0, eq);
                string val = token.substr(eq + 1);
                params[key] = val;
            }
        }

        if (amp == string::npos) {
            break;
        }
        start = amp + 1;
    }

    const vector<string> ordered_keys = {"username", "pwd", "profile", "role", "key"};
    for (const string& key : ordered_keys) {
        cout << key << ": " << params[key] << '\n';
    }

    return 0;
}
