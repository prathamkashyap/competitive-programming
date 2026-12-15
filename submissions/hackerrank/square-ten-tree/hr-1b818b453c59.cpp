#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

void reduceNumber(string &s) {
    size_t pos = s.find_first_not_of('0');

    if (pos == string::npos)
        s = "0";
    else
        s.erase(0, pos);
}

string addStrings(const string &a, const string &b) {
    int i = (int)a.size() - 1;
    int j = (int)b.size() - 1;
    int carry = 0;

    string result;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;

        if (i >= 0)
            sum += a[i--] - '0';

        if (j >= 0)
            sum += b[j--] - '0';

        result.push_back(char('0' + sum % 10));
        carry = sum / 10;
    }

    reverse(result.begin(), result.end());
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string l, r;
    cin >> l >> r;

    if (l.size() == r.size()) {
        int common = 0;

        while (common < (int)l.size() && l[common] == r[common])
            common++;

        if (common == (int)l.size()) {
            cout << "1\n";
            cout << "0 1\n";
            return 0;
        }

        l = l.substr(common);
        r = r.substr(common);

        r[0] = char('0' + (r[0] - '0') - (l[0] - '0'));
        l[0] = '0';

        reduceNumber(l);
    }

    vector<pair<string, int>> leftBlocks;
    vector<pair<string, int>> rightBlocks;

    string diff(max((int)r.size() - 1, 0), '9');

    int i = (int)l.size() - 1;
    int j = (int)diff.size() - 1;

    while (i >= 0 && j >= 0) {
        diff[j] = char('0' + (diff[j] - '0') - (l[i] - '0'));
        i--;
        j--;
    }

    diff = addStrings(diff, "2");

    double power = 0.5;
    int level = 0;

    while (!diff.empty()) {
        int len = min((int)diff.size(), (int)ceil(power));

        string part = diff.substr(diff.size() - len, len);
        reduceNumber(part);

        if (part != "0")
            leftBlocks.push_back({part, level});

        diff.erase(diff.size() - len);
        power *= 2;
        level++;
    }

    diff = r;

    diff[0] = char(diff[0] - 1);
    reduceNumber(diff);

    power = 0.5;
    level = 0;

    while (!diff.empty()) {
        int len = min((int)diff.size(), (int)ceil(power));

        string part = diff.substr(diff.size() - len, len);
        reduceNumber(part);

        if (part != "0")
            rightBlocks.push_back({part, level});

        diff.erase(diff.size() - len);
        power *= 2;
        level++;
    }

    if (!leftBlocks.empty() && !rightBlocks.empty() &&
        leftBlocks.back().second == rightBlocks.back().second) {

        leftBlocks.back().first =
            addStrings(leftBlocks.back().first, rightBlocks.back().first);

        rightBlocks.pop_back();
    }

    cout << leftBlocks.size() + rightBlocks.size() << '\n';

    for (const auto &block : leftBlocks)
        cout << block.second << ' ' << block.first << '\n';

    for (int i = (int)rightBlocks.size() - 1; i >= 0; i--)
        cout << rightBlocks[i].second << ' ' << rightBlocks[i].first << '\n';

    return 0;
}
