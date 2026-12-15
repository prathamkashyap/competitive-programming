#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'half' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER n as parameter.
 */

int half(int n) {
    if (n == 1 || n == 2)
        return 1;

    int L = 32 - __builtin_clz(n);

    int G = 1;

    if (n % 2 == 0)
        G ^= L;

    if (G == 1)
        return 1;

    int highest = 31 - __builtin_clz(G);
    int GA = 1 << highest;

    int A = 1 << (GA - 1);

    int GB = G ^ GA;

    int B = 0;

    if (GB != 0)
        B = min((1 << GB) - 1, A >> 1);

    return A - B;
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

        int result = half(n);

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
