#include <iostream>
#include <string>
#include <algorithm>
#include <boost/multiprecision/cpp_int.hpp>

using namespace std;
using boost::multiprecision::cpp_int;

cpp_int toDecimal(const string& s) {
    cpp_int x = 0;

    for (char c : s) {
        int d = (c == '9' ? 8 : c - '0');
        x = x * 9 + d;
    }

    return x;
}

string toLanguage(cpp_int x) {
    if (x == 0)
        return "0";

    bool neg = x < 0;

    if (neg)
        x = -x;

    string s;

    while (x > 0) {
        int d = (x % 9).convert_to<int>();
        s += (d == 8 ? '9' : char('0' + d));
        x /= 9;
    }

    if (neg)
        s += '-';

    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        int idx = -1;

        for (int i = 1; i < (int)s.size(); ++i) {
            if (s[i] == '+' || s[i] == '-' ||
                s[i] == '*' || s[i] == '/') {
                idx = i;
                break;
            }
        }

        string a = s.substr(0, idx);
        string b = s.substr(idx + 1);
        char op = s[idx];

        cpp_int x = toDecimal(a);
        cpp_int y = toDecimal(b);
        cpp_int ans;

        if (op == '+')
            ans = x + y;
        else if (op == '-')
            ans = x - y;
        else if (op == '*')
            ans = x * y;
        else
            ans = x / y;

        cout << toLanguage(ans) << '\n';
    }

    return 0;
}