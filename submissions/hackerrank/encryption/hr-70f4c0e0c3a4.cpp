#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'encryption' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string encryption(string s) {
    string str;

    for (char c : s) {
        if (c != ' ')
            str += c;
    }

    int n = str.size();
    int rows = sqrt(n);
    int cols = rows;

    if (rows * cols < n)
        cols++;

    if (rows * cols < n)
        rows++;

    string ans;

    for (int j = 0; j < cols; j++) {
        if (!ans.empty())
            ans += ' ';

        for (int i = 0; i < rows; i++) {
            int index = i * cols + j;

            if (index < n)
                ans += str[index];
        }
    }

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = encryption(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
