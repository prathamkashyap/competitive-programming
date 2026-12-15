#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

long arrayPairs(vector<int> arr) {
    int n = arr.size();

    vector<int> L(n + 1), R(n + 1);

    // Previous strictly greater element.
    vector<pair<int, int>> st;

    for (int i = 1; i <= n; i++) {
        int x = arr[i - 1];

        while (!st.empty() && st.back().first < x)
            st.pop_back();

        L[i] = st.empty() ? 1 : st.back().second + 1;

        st.push_back({x, i});
    }

    st.clear();

    // Next greater-or-equal element.
    for (int i = n; i >= 1; i--) {
        int x = arr[i - 1];

        while (!st.empty() && st.back().first <= x)
            st.pop_back();

        R[i] = st.empty() ? n : st.back().second - 1;

        st.push_back({x, i});
    }

    /*
        Events:
        At position p, a negative threshold removes pairs,
        and a positive threshold adds pairs.

        Fenwick tree stores frequencies of values seen so far.
    */
    vector<vector<pair<int, int>>> events(n + 1);

    for (int i = 1; i <= n; i++) {
        if (i - L[i] <= R[i] - i) {
            // Enumerate the smaller side: [L[i], i-1].
            for (int j = L[i]; j < i; j++) {
                int limit = arr[i - 1] / arr[j - 1];

                events[i - 1].push_back({limit, -1});
                events[R[i]].push_back({limit, +1});
            }

            // Pairs where the other value is 1.
            events[i].push_back({1, -1});
            events[R[i]].push_back({1, +1});
        } else {
            // Enumerate the smaller side: [i+1, R[i]].
            for (int j = i + 1; j <= R[i]; j++) {
                int limit = arr[i - 1] / arr[j - 1];

                events[L[i] - 1].push_back({limit, -1});
                events[i].push_back({limit, +1});
            }

            events[L[i] - 1].push_back({1, -1});
            events[i - 1].push_back({1, +1});
        }
    }

    // Coordinate compression of array values.
    vector<int> values = arr;
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    int m = values.size();

    auto getIndex = [&](int x) {
        return (int)(lower_bound(values.begin(), values.end(), x)
                     - values.begin()) + 1;
    };

    auto countLE = [&](int x, const vector<int>& bit) {
        if (x < values.front())
            return 0;

        int pos;

        if (x >= values.back())
            pos = m;
        else
            pos = upper_bound(values.begin(), values.end(), x)
                   - values.begin();

        int result = 0;

        while (pos > 0) {
            result += bit[pos];
            pos -= pos & -pos;
        }

        return result;
    };

    vector<int> bit(m + 1, 0);

    auto add = [&](int pos) {
        while (pos <= m) {
            bit[pos]++;
            pos += pos & -pos;
        }
    };

    long long answer = 0;

    for (int i = 1; i <= n; i++) {
        add(getIndex(arr[i - 1]));

        for (auto [limit, sign] : events[i]) {
            int cnt = countLE(abs(limit), bit);

            if (sign == -1)
                answer -= cnt;
            else
                answer += cnt;
        }
    }

    return (long)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string arr_count_temp;
    getline(cin, arr_count_temp);

    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    long result = arrayPairs(arr);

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
