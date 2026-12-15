
#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <algorithm>

using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

// prefixPower[len][d] = sum of x^d for 1 <= x <= len.
vector<array<ll, 27>> prefixPower;

void ensurePowers(int n) {
    if (prefixPower.empty()) {
        prefixPower.resize(1);
        prefixPower[0].fill(0);
    }

    int oldMax = (int)prefixPower.size() - 1;

    if (oldMax >= n) {
        return;
    }

    prefixPower.resize(n + 1);

    for (int len = oldMax + 1; len <= n; ++len) {
        ll power = len;

        for (int d = 1; d <= 26; ++d) {
            prefixPower[len][d] =
                (prefixPower[len - 1][d] + power) % MOD;

            power = power * len % MOD;
        }
    }
}

vector<int> buildSuffixArray(const string& s) {
    int n = (int)s.size();

    vector<int> sa(n), rank(n), temp(n);

    for (int i = 0; i < n; ++i) {
        sa[i] = i;
        rank[i] = s[i] - 'a';
    }

    for (int len = 1; len < n; len *= 2) {
        auto cmp = [&](int i, int j) {
            if (rank[i] != rank[j]) {
                return rank[i] < rank[j];
            }

            int ri = (i + len < n) ? rank[i + len] : -1;
            int rj = (j + len < n) ? rank[j + len] : -1;

            return ri < rj;
        };

        sort(sa.begin(), sa.end(), cmp);

        temp[sa[0]] = 0;

        for (int i = 1; i < n; ++i) {
            int prev = sa[i - 1];
            int cur = sa[i];

            pair<int, int> prevKey = {
                rank[prev],
                prev + len < n ? rank[prev + len] : -1
            };

            pair<int, int> curKey = {
                rank[cur],
                cur + len < n ? rank[cur + len] : -1
            };

            temp[cur] = temp[prev] + (prevKey != curKey);
        }

        rank.swap(temp);

        if (rank[sa[n - 1]] == n - 1) {
            break;
        }
    }

    return sa;
}

vector<int> buildLCP(const string& s, const vector<int>& sa) {
    int n = (int)s.size();

    vector<int> rank(n), lcp(n, 0);

    for (int i = 0; i < n; ++i) {
        rank[sa[i]] = i;
    }

    int matched = 0;

    for (int i = 0; i < n; ++i) {
        int r = rank[i];

        if (r == 0) {
            matched = 0;
            continue;
        }

        int j = sa[r - 1];

        while (i + matched < n &&
               j + matched < n &&
               s[i + matched] == s[j + matched]) {
            ++matched;
        }

        lcp[r] = matched;

        if (matched > 0) {
            --matched;
        }
    }

    return lcp;
}

int superFunctionalStrings(string s) {
    int n = (int)s.size();

    ensurePowers(n);

    vector<int> sa = buildSuffixArray(s);
    vector<int> lcp = buildLCP(s, sa);

    // Store every occurrence of each character.
    array<vector<int>, 26> occurrences;

    for (int i = 0; i < n; ++i) {
        occurrences[s[i] - 'a'].push_back(i);
    }

    ll answer = 0;

    // Process suffixes in lexicographical order.
    for (int i = 0; i < n; ++i) {
        int start = sa[i];
        int suffixLength = n - start;

        // Prefixes of length <= lcp[i] have already
        // appeared as substrings of an earlier suffix.
        int minLength = lcp[i] + 1;

        // Lengths at which a new distinct character appears.
        vector<int> thresholds;
        thresholds.reserve(26);

        for (int c = 0; c < 26; ++c) {
            const auto& positions = occurrences[c];

            auto it = lower_bound(
                positions.begin(),
                positions.end(),
                start
            );

            if (it != positions.end()) {
                thresholds.push_back(*it - start + 1);
            }
        }

        sort(thresholds.begin(), thresholds.end());

        int distinct = (int)thresholds.size();

        // Between consecutive thresholds, the number
        // of distinct characters remains constant.
        for (int j = 0; j < distinct; ++j) {
            int left = thresholds[j];

            int right = (j + 1 < distinct)
                            ? thresholds[j + 1] - 1
                            : suffixLength;

            left = max(left, minLength);

            if (left > right) {
                continue;
            }

            int d = j + 1;

            ll contribution =
                prefixPower[right][d] -
                prefixPower[left - 1][d];

            contribution %= MOD;

            if (contribution < 0) {
                contribution += MOD;
            }

            answer = (answer + contribution) % MOD;
        }
    }

    return (int)answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        cout << superFunctionalStrings(s) << '\n';
    }

    return 0;
}
