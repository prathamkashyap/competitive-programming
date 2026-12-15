#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'changeBits' function below.
 *
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 *  3. STRING_ARRAY queries
 */

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

void changeBits(string a, string b, vector<string> queries) {
    int n = static_cast<int>(a.size());
    // Store in LSB-first order: index 0 is LSB, index n - 1 is MSB.
    // Allocate extra space up to n + 2 in case idx reaches n + 1.
    int max_bits = n + 2;
    vector<int> bitA(max_bits, 0), bitB(max_bits, 0);

    for (int i = 0; i < n; ++i) {
        bitA[n - 1 - i] = a[i] - '0';
        bitB[n - 1 - i] = b[i] - '0';
    }

    set<int> ones;   // indices where bitA[i] == 1 && bitB[i] == 1
    set<int> zeros;  // indices where bitA[i] == 0 && bitB[i] == 0

    auto sync_pos = [&](int pos) {
        ones.erase(pos);
        zeros.erase(pos);
        if (bitA[pos] == 1 && bitB[pos] == 1) {
            ones.insert(pos);
        } else if (bitA[pos] == 0 && bitB[pos] == 0) {
            zeros.insert(pos);
        }
    };

    for (int i = 0; i < max_bits; ++i) {
        sync_pos(i);
    }

    string ans;
    ans.reserve(queries.size());

    for (const string& q : queries) {
        istringstream iss(q);
        string cmd;
        int idx;
        iss >> cmd >> idx;

        if (cmd == "set_a") {
            int x;
            iss >> x;
            bitA[idx] = x;
            sync_pos(idx);
        } else if (cmd == "set_b") {
            int x;
            iss >> x;
            bitB[idx] = x;
            sync_pos(idx);
        } else if (cmd == "get_c") {
            int last_one = -1;
            int last_zero = -1;

            auto it1 = ones.lower_bound(idx);
            if (it1 != ones.begin()) {
                last_one = *prev(it1);
            }

            auto it0 = zeros.lower_bound(idx);
            if (it0 != zeros.begin()) {
                last_zero = *prev(it0);
            }

            int carry_in = (last_one > last_zero) ? 1 : 0;
            int sum_bit = bitA[idx] ^ bitB[idx] ^ carry_in;
            ans.push_back(static_cast<char>('0' + sum_bit));
        }
    }

    cout << ans << '\n';
}

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int ab_size = stoi(first_multiple_input[0]);

    int queries_size = stoi(first_multiple_input[1]);

    string a;
    getline(cin, a);

    string b;
    getline(cin, b);

    vector<string> queries(queries_size);

    for (int i = 0; i < queries_size; i++) {
        string queries_item;
        getline(cin, queries_item);

        queries[i] = queries_item;
    }

    changeBits(a, b, queries);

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
