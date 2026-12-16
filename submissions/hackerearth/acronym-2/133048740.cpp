#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    vector<string> disliked(k);
    for (int i = 0; i < k; i++) {
        cin >> disliked[i];
    }

    int n;
    cin >> n;

    string word;
    string ans;

    for (int i = 0; i < n; i++) {
        cin >> word;

        bool ignore = false;

        for (const string& bad : disliked) {
            if (word.find(bad) != string::npos) {
                ignore = true;
                break;
            }
        }

        if (!ignore) {
            if (!ans.empty()) ans += '.';
            ans += char(toupper(word[0]));
        }
    }

    cout << ans << '\n';

    return 0;
}