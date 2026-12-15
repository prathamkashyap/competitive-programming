#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'appendAndDelete' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. STRING t
 *  3. INTEGER k
 */

string appendAndDelete(string s, string t, int k) {
    int common = 0;
    int s_len = s.size();
    int t_len = t.size();
    
    // Find the common prefix length
    while (common < s_len && common < t_len && s[common] == t[common]) {
        common++;
    }

    // Operations required to match t
    int operations = (s_len - common) + (t_len - common);
    
    // Check if k operations are sufficient
    if (operations > k) {
        return "No";
    }
    
    // If operations perfectly fit into k or extra operations can be nullified
    if ((k - operations) % 2 == 0 || k >= (s_len + t_len)) {
        return "Yes";
    }

    return "No";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string t;
    getline(cin, t);

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    string result = appendAndDelete(s, t, k);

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
