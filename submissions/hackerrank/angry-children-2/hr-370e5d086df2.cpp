#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'angryChildren' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY packets
 */

long angryChildren(int k, vector<int> packets) {
    sort(packets.begin(), packets.end());

    int n = packets.size();

    long long current = 0;
    long long sum = 0;

    for (int i = 0; i < k; i++) {
        current += 1LL * packets[i] * (2LL * i - k + 1);
        sum += packets[i];
    }

    long long answer = current;

    for (int i = k; i < n; i++) {
        long long oldValue = packets[i - k];
        long long newValue = packets[i];

        current += 1LL * (k + 1) * oldValue;
        current -= 2LL * sum;
        current += 1LL * (k - 1) * newValue;

        sum += newValue - oldValue;

        answer = min(answer, current);
    }

    return (long)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    vector<int> packets(n);

    for (int i = 0; i < n; i++) {
        string packets_item_temp;
        getline(cin, packets_item_temp);

        int packets_item = stoi(ltrim(rtrim(packets_item_temp)));

        packets[i] = packets_item;
    }

    long result = angryChildren(k, packets);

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
