#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'iterateIt' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY a as parameter.
 */

#include <algorithm>
#include <bitset>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

int iterateIt(vector<int> a) {
    // 1. Deduplicate initial array
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());

    // If all elements are equal, the first iteration produces an empty array
    if (a.size() <= 1) {
        return 1;
    }

    // 2. Simulate step 1 explicitly to obtain distinct positive differences
    int max_val = a.back() - a.front();
    vector<bool> seen(max_val + 1, false);
    int n = static_cast<int>(a.size());

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            seen[a[j] - a[i]] = true;
        }
    }

    // 3. Compute GCD of S_1 and normalize values
    int g = 0;
    for (int d = 1; d <= max_val; ++d) {
        if (seen[d]) {
            g = gcd(g, d);
        }
    }

    constexpr int MAX_LIMIT = 50005;
    bitset<MAX_LIMIT> bs;
    for (int d = 1; d <= max_val; ++d) {
        if (seen[d]) {
            bs.set(d / g);
        }
    }

    max_val /= g;
    int rep = 1;

    // 4. Simulate remaining steps using bitset right-shifts
    while (bs.any()) {
        // Shortcut: if both 1 and 2 are present, it takes exact max_val steps to empty
        if (bs.test(1) && bs.test(2)) {
            return rep + max_val;
        }

        bitset<MAX_LIMIT> next_bs;
        int min_val = static_cast<int>(bs._Find_first());

        for (int y = min_val; y < MAX_LIMIT; y = static_cast<int>(bs._Find_next(y))) {
            next_bs |= (bs >> y);
        }

        next_bs.reset(0); // Exclude x == y (difference of 0)
        max_val -= min_val;
        bs = next_bs;
        ++rep;
    }

    return rep;
}


int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string a_count_temp;
    getline(cin, a_count_temp);

    int a_count = stoi(ltrim(rtrim(a_count_temp)));

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(a_count);

    for (int i = 0; i < a_count; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    int result = iterateIt(a);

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
