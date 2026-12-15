#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'fairCut' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY arr
 */

long fairCut(int k, vector<int> arr) {
    int n = arr.size();

    if (k > n - k)
        k = n - k;

    sort(arr.begin(), arr.end());

    vector<bool> selected(n + 1, false);

    int x = (n + 1) / 2;

    if (k % 2 == 0) {
        for (int i = 0; i < k / 2; i++) {
            selected[x - (2 * i + 1)] = true;
            selected[x + (2 * i + 1)] = true;
        }
    } else {
        selected[x] = true;

        for (int i = 0; i < k / 2; i++) {
            selected[x - 2 * (i + 1)] = true;
            selected[x + 2 * (i + 1)] = true;
        }
    }

    long long answer = 0;
    long long sumA = 0, sumB = 0;
    long long countA = 0, countB = 0;

    for (int i = 1; i <= n; i++) {
        long long value = arr[i - 1];

        if (selected[i]) {
            answer += value * countB - sumB;
            sumA += value;
            countA++;
        } else {
            answer += value * countA - sumA;
            sumB += value;
            countB++;
        }
    }

    return (long)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    long result = fairCut(k, arr);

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
