#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts LONG_INTEGER_ARRAY d as parameter.
 */

long solve(vector<long> d) {
    vector<long> values = d;
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    int n = values.size();

    vector<long long> seenBIT(n + 1, 0), pairBIT(n + 1, 0);
    vector<int> frequency(n, 0);
    vector<long long> seenBefore(n, 0), pairsBefore(n, 0);

    auto query = [](const vector<long long>& bit, int i) {
        long long sum = 0;
        while (i > 0) {
            sum += bit[i];
            i -= i & -i;
        }
        return sum;
    };

    auto update = [n](vector<long long>& bit, int i, long long value) {
        while (i <= n) {
            bit[i] += value;
            i += i & -i;
        }
    };

    long long answer = 0;

    for (long x : d) {
        int pos = lower_bound(values.begin(), values.end(), x)
                  - values.begin() + 1;
        int id = pos - 1;

        if (frequency[id] == 0) {
            seenBefore[id] = query(seenBIT, pos - 1);
            pairsBefore[id] = query(pairBIT, pos - 1);

            update(pairBIT, pos, seenBefore[id]);
            update(seenBIT, pos, 1);

            answer += pairsBefore[id];
        } else {
            long long newSmaller =
                query(seenBIT, pos - 1) - seenBefore[id];

            update(pairBIT, pos, newSmaller);

            answer += query(pairBIT, pos - 1) - pairsBefore[id];
        }

        frequency[id]++;
    }

    return static_cast<long>(answer);
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string d_count_temp;
    getline(cin, d_count_temp);

    int d_count = stoi(ltrim(rtrim(d_count_temp)));

    string d_temp_temp;
    getline(cin, d_temp_temp);

    vector<string> d_temp = split(rtrim(d_temp_temp));

    vector<long> d(d_count);

    for (int i = 0; i < d_count; i++) {
        long d_item = stol(d_temp[i]);

        d[i] = d_item;
    }

    long result = solve(d);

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
