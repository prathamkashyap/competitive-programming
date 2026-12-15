#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

long bricksGame(vector<long> arr) {
    int n = arr.size();

    vector<long long> suffix(n + 1, 0);
    vector<long long> dp(n + 4, 0);

    for (int i = n - 1; i >= 0; i--)
        suffix[i] = suffix[i + 1] + arr[i];

    for (int i = n - 1; i >= 0; i--) {
        dp[i] = suffix[i] - dp[i + 1];

        if (i + 2 <= n)
            dp[i] = max(dp[i], suffix[i] - dp[i + 2]);

        if (i + 3 <= n)
            dp[i] = max(dp[i], suffix[i] - dp[i + 3]);
    }

    return dp[0];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);
    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string arr_count_temp;
        getline(cin, arr_count_temp);
        int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

        string arr_temp_temp;
        getline(cin, arr_temp_temp);

        vector<string> arr_temp = split(rtrim(arr_temp_temp));
        vector<long> arr(arr_count);

        for (int i = 0; i < arr_count; i++) {
            long arr_item = stol(arr_temp[i]);
            arr[i] = arr_item;
        }

        long result = bricksGame(arr);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(
            s.begin(),
            s.end(),
            not1(ptr_fun<int, int>(isspace))
        )
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(
            s.rbegin(),
            s.rend(),
            not1(ptr_fun<int, int>(isspace))
        ).base(),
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
