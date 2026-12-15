#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'isValid' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string isValid(string s) {
    vector<int> count(26, 0);

    for (char c : s)
        count[c - 'a']++;

    map<int, int> frequencies;

    for (int x : count) {
        if (x > 0)
            frequencies[x]++;
    }

    if (frequencies.size() == 1)
        return "YES";

    if (frequencies.size() >= 3)
        return "NO";

    auto it = frequencies.begin();

    int low = it->first;
    int lowCount = it->second;

    ++it;

    int high = it->first;
    int highCount = it->second;

    bool canDropLow = (lowCount == 1 && low == 1);
    bool canTrimHigh = (highCount == 1 && high == low + 1);

    return (canDropLow || canTrimHigh) ? "YES" : "NO";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = isValid(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
