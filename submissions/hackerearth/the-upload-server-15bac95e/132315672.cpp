#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <limits>

using namespace std;

bool isInteger(const string& s) {
    if (s.empty() || s[0] == '0')
        return false;

    for (char c : s) {
        if (c < '0' || c > '9')
            return false;
    }

    return true;
}

bool isName(const string& s) {
    for (char c : s) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
            return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (n--) {
        string line, word;
        getline(cin, line);

        stringstream ss(line);
        vector<string> v;

        while (ss >> word)
            v.push_back(word);

        int names = 0, nums = 0;

        for (const string& s : v) {
            if (isName(s))
                ++names;
            else if (isInteger(s))
                ++nums;
        }

        if (names == 1 && nums == 1 && v.size() == 2)
            cout << "M\n";
        else if (names == 1 && nums == 2 && v.size() == 3)
            cout << "V\n";
        else
            cout << "N\n";
    }

    return 0;
}