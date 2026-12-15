#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'substrings' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING n as parameter.
 */

int substrings(string n) {
    const long long MOD = 1000000007LL;

    long long current = 0;
    long long total = 0;

    for (int i = 0; i < n.size(); i++) {
        int digit = n[i] - '0';

        current = (current * 10 + digit * (i + 1)) % MOD;
        total = (total + current) % MOD;
    }

    return total;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n;
    getline(cin, n);

    int result = substrings(n);

    fout << result << "\n";

    fout.close();

    return 0;
}
