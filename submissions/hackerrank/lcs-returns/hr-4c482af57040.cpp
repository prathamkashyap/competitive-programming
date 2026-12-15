#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'tutzkiAndLcs' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 */

int tutzkiAndLcs(string a, string b) {
    int n = a.size();
    int m = b.size();

    vector<vector<short>> pre(n + 1, vector<short>(m + 1, 0));
    vector<vector<short>> suf(n + 1, vector<short>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                pre[i][j] = pre[i - 1][j - 1] + 1;
            else
                pre[i][j] = max(pre[i - 1][j], pre[i][j - 1]);
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            if (a[i] == b[j])
                suf[i][j] = suf[i + 1][j + 1] + 1;
            else
                suf[i][j] = max(suf[i + 1][j], suf[i][j + 1]);
        }
    }

    int L = pre[n][m];
    int answer = 0;

    vector<int> seen(256, 0);
    int stamp = 0;

    for (int i = 0; i <= n; i++) {
        ++stamp;

        for (int j = 0; j < m; j++) {
            if (pre[i][j] + suf[i][j + 1] == L)
                seen[(unsigned char)b[j]] = stamp;
        }

        for (int c = 0; c < 256; c++) {
            if (seen[c] == stamp)
                ++answer;
        }
    }

    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string a;
    getline(cin, a);

    string b;
    getline(cin, b);

    int result = tutzkiAndLcs(a, b);

    fout << result << "\n";

    fout.close();

    return 0;
}
