#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'verticalRooks' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY r1
 *  2. INTEGER_ARRAY r2
 */

string verticalRooks(vector<int> r1, vector<int> r2) {
    int xr = 0;

    for (int i = 0; i < r1.size(); i++)
        xr ^= abs(r1[i] - r2[i]) - 1;

    return xr ? "player-2" : "player-1";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<int> r1(n);

        for (int i = 0; i < n; i++) {
            string r1_item_temp;
            getline(cin, r1_item_temp);

            int r1_item = stoi(ltrim(rtrim(r1_item_temp)));

            r1[i] = r1_item;
        }

        vector<int> r2(n);

        for (int i = 0; i < n; i++) {
            string r2_item_temp;
            getline(cin, r2_item_temp);

            int r2_item = stoi(ltrim(rtrim(r2_item_temp)));

            r2[i] = r2_item;
        }

        string result = verticalRooks(r1, r2);

        fout << result << "\n";
    }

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
