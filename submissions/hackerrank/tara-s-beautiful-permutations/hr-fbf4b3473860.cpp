#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'beautifulPermutations' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

int beautifulPermutations(vector<int> arr) {
    const long long MOD = 1000000007LL;

    int n = arr.size();
    unordered_map<int, int> freq;

    for (int x : arr)
        freq[x]++;

    int k = 0;

    for (auto &[x, cnt] : freq)
        if (cnt == 2)
            k++;

    vector<long long> fact(n + 1, 1);
    vector<long long> invFact(n + 1, 1);

    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % MOD;

    auto modPow = [&](long long a, long long e) {
        long long result = 1;

        while (e > 0) {
            if (e & 1)
                result = result * a % MOD;

            a = a * a % MOD;
            e >>= 1;
        }

        return result;
    };

    invFact[n] = modPow(fact[n], MOD - 2);

    for (int i = n; i >= 1; i--)
        invFact[i - 1] = invFact[i] * i % MOD;

    auto combination = [&](int a, int b) {
        if (b < 0 || b > a)
            return 0LL;

        return fact[a] * invFact[b] % MOD * invFact[a - b] % MOD;
    };

    long long inv2 = (MOD + 1) / 2;
    long long answer = 0;

    for (int j = 0; j <= k; j++) {
        long long term = combination(k, j);
        term = term * fact[n - j] % MOD;
        term = term * modPow(inv2, k - j) % MOD;

        if (j % 2 == 0)
            answer = (answer + term) % MOD;
        else
            answer = (answer - term + MOD) % MOD;
    }

    return (int)answer;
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

        int result = beautifulPermutations(arr);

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
