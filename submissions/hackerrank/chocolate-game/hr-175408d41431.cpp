#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'chocolateGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

long chocolateGame(vector<int> arr) {
    unordered_map<int, long long> prefixes[2];

    long long loses = 0;
    int prev = arr[0];

    int currXor[2] = {arr[0], 0};
    int parity = 1;

    prefixes[0][0] = 1;
    prefixes[1][0] = 1;
    prefixes[0][arr[0]] = 1;

    for (int i = 1; i < (int)arr.size(); i++) {
        currXor[parity] ^= (arr[i] - prev);

        loses += prefixes[parity][currXor[parity]];

        prefixes[parity][currXor[parity]]++;
        prefixes[parity][currXor[parity] ^ arr[i]]++;

        parity ^= 1;
        prev = arr[i];
    }

    long long n = arr.size();

    return n * (n - 1) / 2 - loses;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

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

    long result = chocolateGame(arr);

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
