#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'separateNumbers' function below.
 *
 * The function accepts STRING s as parameter.
 */

void separateNumbers(string s) {
    int n = s.size();

    for (int len = 1; len <= n / 2; len++) {
        if (s[0] == '0')
            break;

        string first = s.substr(0, len);
        string expected = first;
        int pos = len;

        while (pos < n) {
            expected = to_string(stoll(expected) + 1);

            if (s.compare(pos, expected.size(), expected) != 0)
                break;

            pos += expected.size();
        }

        if (pos == n) {
            cout << "YES " << first << "\n";
            return;
        }
    }

    cout << "NO\n";
}

int main()
{
    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string s;
        getline(cin, s);

        separateNumbers(s);
    }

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
