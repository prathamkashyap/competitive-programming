#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'stonePiles' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

string stonePiles(vector<int> arr) {
    static vector<int> sg(51, -1);

    if (sg[1] == -1) {
        sg[0] = 0;

        for (int n = 1; n <= 50; n++) {
            set<int> reachable;

            function<void(int, int, int, int)> dfs =
                [&](int remaining, int next, int xr, int parts) {
                    if (remaining == 0) {
                        if (parts >= 2)
                            reachable.insert(xr);
                        return;
                    }

                    for (int x = next; x <= remaining; x++)
                        dfs(remaining - x, x + 1, xr ^ sg[x], parts + 1);
                };

            dfs(n, 1, 0, 0);

            int g = 0;
            while (reachable.count(g))
                g++;

            sg[n] = g;
        }
    }

    int xr = 0;

    for (int x : arr)
        xr ^= sg[x];

    return xr ? "ALICE" : "BOB";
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

        vector<int> arr(arr_count);

        for (int i = 0; i < arr_count; i++) {
            int arr_item = stoi(arr_temp[i]);

            arr[i] = arr_item;
        }

        string result = stonePiles(arr);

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
