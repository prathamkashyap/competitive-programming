#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the solve function below.
struct AndEvent {
    int value, pos, end;
};

struct Query {
    int l, r, x, id;
};

class Fenwick2D {
    int n;
    vector<vector<int>> coords, bitCount;
    vector<vector<long long>> bitSum;

public:
    Fenwick2D(int n, const vector<AndEvent>& events) : n(n) {
        coords.resize(n + 1);
        bitCount.resize(n + 1);
        bitSum.resize(n + 1);

        for (const auto& e : events) {
            for (int i = e.pos + 1; i <= n; i += i & -i) {
                coords[i].push_back(e.end);
            }
        }

        for (int i = 1; i <= n; ++i) {
            auto& c = coords[i];

            sort(c.begin(), c.end());
            c.erase(unique(c.begin(), c.end()), c.end());

            bitCount[i].assign(c.size() + 1, 0);
            bitSum[i].assign(c.size() + 1, 0LL);
        }
    }

    void add(int pos, int end, int delta) {
        for (int i = pos + 1; i <= n; i += i & -i) {
            int j = lower_bound(
                coords[i].begin(), coords[i].end(), end
            ) - coords[i].begin() + 1;

            for (; j < (int)bitCount[i].size(); j += j & -j) {
                bitCount[i][j] += delta;
                bitSum[i][j] += 1LL * delta * end;
            }
        }
    }

    pair<long long, long long> prefix(int posCount, int maxEnd) const {
        long long count = 0, sum = 0;

        for (int i = posCount; i > 0; i -= i & -i) {
            int j = upper_bound(
                coords[i].begin(), coords[i].end(), maxEnd
            ) - coords[i].begin();

            for (; j > 0; j -= j & -j) {
                count += bitCount[i][j];
                sum += bitSum[i][j];
            }
        }

        return {count, sum};
    }
};

vector<int> solve(vector<long> a, vector<vector<long>> queries) {
    int n = (int)a.size();
    int q = (int)queries.size();

    vector<AndEvent> events;
    events.reserve((size_t)n * 18);

    // Compress the distinct AND values for each starting index.
    vector<pair<int, int>> prev, cur;

    for (int i = n - 1; i >= 0; --i) {
        cur.clear();
        cur.push_back({(int)a[i], i});

        for (const auto& p : prev) {
            int value = (int)a[i] & p.first;

            if (value != cur.back().first) {
                cur.push_back({value, p.second});
            }
        }

        for (const auto& p : cur) {
            events.push_back({p.first, i, p.second});
        }

        prev = cur;
    }

    // Activate AND values in increasing order.
    sort(events.begin(), events.end(),
         [](const AndEvent& a, const AndEvent& b) {
             return a.value < b.value;
         });

    vector<Query> qs(q);

    for (int i = 0; i < q; ++i) {
        qs[i] = {
            (int)queries[i][0] - 1,
            (int)queries[i][1] - 1,
            (int)queries[i][2],
            i
        };
    }

    sort(qs.begin(), qs.end(),
         [](const Query& a, const Query& b) {
             return a.x < b.x;
         });

    Fenwick2D fw(n, events);

    // Minimum endpoint among all activated AND values at each position.
    vector<int> firstEnd(n, -1);
    vector<int> ans(q, 0);

    size_t ptr = 0;

    for (const auto& qu : qs) {
        while (ptr < events.size() &&
               events[ptr].value <= qu.x) {

            const AndEvent& e = events[ptr++];

            // Keep the earliest qualifying endpoint.
            if (firstEnd[e.pos] == -1 ||
                e.end < firstEnd[e.pos]) {

                if (firstEnd[e.pos] != -1) {
                    fw.add(e.pos, firstEnd[e.pos], -1);
                }

                firstEnd[e.pos] = e.end;
                fw.add(e.pos, firstEnd[e.pos], 1);
            }
        }

        // Starts in [L, R], with qualifying endpoint <= R.
        auto right = fw.prefix(qu.r + 1, qu.r);
        auto left = fw.prefix(qu.l, qu.r);

        long long count = right.first - left.first;
        long long sum = right.second - left.second;

        ans[qu.id] = (int)(count * (qu.r + 1LL) - sum);
    }

    return ans;
}


int main() {
    ofstream fout(getenv("OUTPUT_PATH"));

    int n, q;
    cin >> n >> q;

    vector<long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<vector<long>> queries(q, vector<long>(3));

    for (int i = 0; i < q; ++i) {
        for (int j = 0; j < 3; ++j) {
            cin >> queries[i][j];
        }
    }

    vector<int> result = solve(a, queries);

    for (int i = 0; i < (int)result.size(); ++i) {
        fout << result[i] << '\n';
    }

    fout.close();
    return 0;
}


vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
