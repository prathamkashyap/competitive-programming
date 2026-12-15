#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY A as parameter.
 */

long solve(vector<int> A) {
    const long long MOD = 1000000007LL;

    struct Plateau {
        int start;
        int end;
        int value;
    };

    int n = A.size();

    map<int, Plateau> byStart;
    map<int, Plateau> byEnd;

    for (int i = 0; i < n; i++) {
        Plateau p{i, i, A[i]};
        byStart[i] = p;
        byEnd[i] = p;
    }

    auto normalize = [&](int x) {
        x %= n;
        if (x < 0)
            x += n;
        return x;
    };

    auto totalCount = [&](long long x) -> long long {
        long long s = x * (x + 1) / 2 % MOD;
        return s * (s + 1) / 2 % MOD;
    };

    auto calculateCounts = [&](long long x) -> long long {
        return x * (x + 1) * (x + 2) / 6 % MOD;
    };

    auto temp = [&](long long x) -> long long {
        return x * (x + 1) / 2 % MOD;
    };

    function<long long(long long, long long)> countInverse =
        [&](long long c1, long long len) -> long long {
            if (c1 <= len / 2) {
                long long value =
                    -4 * c1 * c1 * c1
                    + len * len * len
                    + 6 * c1 * c1 * len
                    - 3 * c1 * len * len
                    - 3 * c1 * len
                    + 3 * len * len
                    - 2 * c1
                    + 2 * len;

                return (value / 6) % MOD;
            }

            long long value =
                countInverse(len - c1 - 1, len)
                - temp(c1 + 1)
                + temp(len - c1);

            value %= MOD;

            if (value < 0)
                value += MOD;

            return value;
        };

    long long subtract = 0;

    Plateau cur = byStart[0];
    byStart.erase(0);
    byEnd.erase(0);

    while (true) {
        if (byStart.empty()) {
            long long total = totalCount(n);

            long long answer =
                ((long long)cur.value * total + subtract) % MOD;

            if (answer < 0)
                answer += MOD;

            return (long)answer;
        }

        Plateau prev = byEnd[normalize(cur.start - 1)];

        // Extend plateau to the left.
        if (prev.value == cur.value) {
            cur = {
                prev.start,
                cur.end,
                cur.value
            };

            byStart.erase(prev.start);
            byEnd.erase(prev.end);

            continue;
        }

        Plateau next = byStart[normalize(cur.end + 1)];

        // Extend plateau to the right.
        if (next.value == cur.value) {
            cur = {
                cur.start,
                next.end,
                cur.value
            };

            byStart.erase(next.start);
            byEnd.erase(next.end);

            continue;
        }

        // Both neighbours are larger:
        // raise the current plateau to the smaller neighbour.
        if (next.value > cur.value &&
            prev.value > cur.value) {

            int nextValue = min(next.value, prev.value);

            long long delta =
                (long long)(nextValue - cur.value);

            if (cur.end >= cur.start) {
                long long len =
                    normalize(cur.end - cur.start + 1);

                delta *= calculateCounts(len);
            }
            else {
                long long c1 =
                    n - cur.start;

                long long len =
                    normalize(cur.end + 1 - cur.start);

                delta *= countInverse(c1, len);
            }

            delta %= MOD;

            subtract -= delta;
            subtract %= MOD;

            cur = {
                cur.start,
                cur.end,
                nextValue
            };

            continue;
        }

        // Move to whichever neighbour is smaller.
        bool goBack = prev.value < cur.value;

        Plateau successor =
            goBack ? prev : next;

        byStart.erase(successor.start);
        byEnd.erase(successor.end);

        byStart[cur.start] = cur;
        byEnd[cur.end] = cur;

        cur = successor;
    }
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string A_temp_temp;
    getline(cin, A_temp_temp);

    vector<string> A_temp = split(rtrim(A_temp_temp));

    vector<int> A(n);

    for (int i = 0; i < n; i++) {
        int A_item = stoi(A_temp[i]);

        A[i] = A_item;
    }

    int result = solve(A);

    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
