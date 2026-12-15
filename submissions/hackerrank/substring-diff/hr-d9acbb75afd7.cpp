#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'substringDiff' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. STRING s1
 *  3. STRING s2
 */

int substringDiff(int k, string s1, string s2) {
    int n = s1.size();
    int m = s2.size();
    int ans = 0;

    for (int d = -m + 1; d < n; d++) {
        int i = max(0, d);
        int j = max(0, -d);

        int left = 0;
        int diff = 0;

        for (int right = 0; i + right < n && j + right < m; right++) {
            if (s1[i + right] != s2[j + right])
                diff++;

            while (diff > k) {
                if (s1[i + left] != s2[j + left])
                    diff--;
                left++;
            }

            ans = max(ans, right - left + 1);
        }
    }

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int k = stoi(first_multiple_input[0]);

        string s1 = first_multiple_input[1];

        string s2 = first_multiple_input[2];

        int result = substringDiff(k, s1, s2);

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
