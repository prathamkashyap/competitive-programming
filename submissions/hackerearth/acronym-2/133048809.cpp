#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <cctype>

using namespace std;

int main() {
    int k;
    if (!(cin >> k)) return 0;

    unordered_set<string> disliked;
    for (int i = 0; i < k; i++) {
        string bad;
        cin >> bad;
        disliked.insert(bad);
    }

    int n;
    cin >> n;

    string word;
    string ans = "";

    for (int i = 0; i < n; i++) {
        cin >> word;

        // Only ignore if the entire word matches a disliked word
        if (disliked.count(word)) {
            continue;
        }

        if (!ans.empty()) {
            ans += '.';
        }
        ans += static_cast<char>(toupper(word[0]));
    }

    cout << ans << '\n';
    return 0;
}
