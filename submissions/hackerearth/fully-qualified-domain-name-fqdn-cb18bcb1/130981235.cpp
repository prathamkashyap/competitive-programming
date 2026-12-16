// #include<bits/stdc++.h>
// using namespace std;

// string Solve (string x) {
//    // Write your code here
   
// }

// int main() {

//     ios::sync_with_stdio(0);
//     cin.tie(0);
//     int T;
//     cin >> T;
//     for(int t_i = 0; t_i < T; t_i++)
//     {
//         string x;
//         cin >> x;

//         string out_;
//         out_ = Solve(x);
//         cout << out_;
//         cout << "\n";
//     }
// }

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

using namespace std;

bool validDomain(const string& s) {
    // Maximum hostname length
    if (s.empty() || s.length() > 253)
        return false;

    // No trailing dot
    if (s.back() == '.')
        return false;

    vector<string> labels;
    string label;

    stringstream ss(s);

    while (getline(ss, label, '.')) {
        labels.push_back(label);
    }

    // Need at least one level above TLD
    if (labels.size() < 2)
        return false;

    // Validate every label
    for (const string& x : labels) {
        // Length must be 1 to 63
        if (x.empty() || x.length() > 63)
            return false;

        // Cannot start or end with '-'
        if (x.front() == '-' || x.back() == '-')
            return false;

        for (char c : x) {
            if (!isalnum(static_cast<unsigned char>(c)) && c != '-')
                return false;
        }
    }

    // Validate TLD
    const string& tld = labels.back();

    if (tld.length() < 2)
        return false;

    for (char c : tld) {
        if (!isalpha(static_cast<unsigned char>(c)))
            return false;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string s;
        cin >> s;

        cout << (validDomain(s) ? "true" : "false") << '\n';
    }

    return 0;
}