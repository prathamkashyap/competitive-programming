
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> suffixArray(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> sa(n), rank(n);
    vector<int> count(max(256, n), 0);

    for (int i = 0; i < n; ++i) {
        count[static_cast<unsigned char>(s[i])]++;
    }

    for (int i = 1; i < static_cast<int>(count.size()); ++i) {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; --i) {
        sa[--count[static_cast<unsigned char>(s[i])]] = i;
    }

    int classes = 1;
    rank[sa[0]] = 0;

    for (int i = 1; i < n; ++i) {
        if (s[sa[i]] != s[sa[i - 1]]) {
            ++classes;
        }
        rank[sa[i]] = classes - 1;
    }

    for (int len = 1; len < n; len *= 2) {
        for (int i = 0; i < n; ++i) {
            sa[i] -= len;
            if (sa[i] < 0) {
                sa[i] += n;
            }
        }

        vector<int> cnt(classes, 0);

        for (int i = 0; i < n; ++i) {
            cnt[rank[sa[i]]]++;
        }

        for (int i = 1; i < classes; ++i) {
            cnt[i] += cnt[i - 1];
        }

        vector<int> newSA(n);

        for (int i = n - 1; i >= 0; --i) {
            int pos = sa[i];
            newSA[--cnt[rank[pos]]] = pos;
        }

        sa.swap(newSA);

        vector<int> newRank(n);
        newRank[sa[0]] = 0;
        classes = 1;

        for (int i = 1; i < n; ++i) {
            pair<int, int> prev = {
                rank[sa[i - 1]],
                rank[(sa[i - 1] + len) % n]
            };

            pair<int, int> curr = {
                rank[sa[i]],
                rank[(sa[i] + len) % n]
            };

            if (curr != prev) {
                ++classes;
            }

            newRank[sa[i]] = classes - 1;
        }

        rank.swap(newRank);

        if (classes == n) {
            break;
        }
    }

    return sa;
}

string morganAndString(const string& a, const string& b) {
    // '{' is greater than every uppercase English letter.
    // '$' is a unique, smallest terminal character.
    string combined = a + '{' + b + '{' + '$';

    vector<int> sa = suffixArray(combined);
    vector<int> rank(combined.size());

    for (int i = 0; i < static_cast<int>(sa.size()); ++i) {
        rank[sa[i]] = i;
    }

    int n = static_cast<int>(a.size());
    int m = static_cast<int>(b.size());
    int offset = n + 1;

    int i = 0, j = 0;
    string result;
    result.reserve(n + m);

    while (i < n && j < m) {
        if (rank[i] < rank[offset + j]) {
            result.push_back(a[i++]);
        } else {
            result.push_back(b[j++]);
        }
    }

    result.append(a, i, string::npos);
    result.append(b, j, string::npos);

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string a, b;
        cin >> a >> b;

        cout << morganAndString(a, b) << '\n';
    }

    return 0;
}
