#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'missileDefend' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY missiles as parameter.
 */

#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

int missileDefend(vector<vector<int>> missiles) {
    vector<pair<int, int>> points;
    points.reserve(missiles.size());

    for (const auto& missile : missiles) {
        int t = missile[0];
        int f = missile[1];

        points.push_back({f - t, f + t});
    }

    sort(points.begin(), points.end(),
         [](const pair<int, int>& a,
            const pair<int, int>& b) {
             if (a.first != b.first) {
                 return a.first > b.first;
             }
             return a.second < b.second;
         });

    vector<int> tails;
    tails.reserve(points.size());

    for (const auto& point : points) {
        int y = point.second;

        auto it = lower_bound(
            tails.begin(),
            tails.end(),
            y,
            greater<int>()
        );

        if (it == tails.end()) {
            tails.push_back(y);
        } else {
            *it = y;
        }
    }

    return static_cast<int>(tails.size());
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> missiles(n);

    for (int i = 0; i < n; i++) {
        missiles[i].resize(2);

        string missiles_row_temp_temp;
        getline(cin, missiles_row_temp_temp);

        vector<string> missiles_row_temp = split(rtrim(missiles_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int missiles_row_item = stoi(missiles_row_temp[j]);

            missiles[i][j] = missiles_row_item;
        }
    }

    int result = missileDefend(missiles);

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
