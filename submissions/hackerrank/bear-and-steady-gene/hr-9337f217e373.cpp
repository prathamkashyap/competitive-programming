#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'steadyGene' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING gene as parameter.
 */

int steadyGene(string gene) {
    int n = gene.size();
    int target = n / 4;

    unordered_map<char, int> id = {
        {'A', 0},
        {'C', 1},
        {'G', 2},
        {'T', 3}
    };

    vector<int> count(4, 0);

    for (char c : gene)
        count[id[c]]++;

    if (count[0] == target &&
        count[1] == target &&
        count[2] == target &&
        count[3] == target)
        return 0;

    int answer = n;
    int left = 0;

    for (int right = 0; right < n; right++) {
        count[id[gene[right]]]--;

        while (left <= right &&
               count[0] <= target &&
               count[1] <= target &&
               count[2] <= target &&
               count[3] <= target) {

            answer = min(answer, right - left + 1);
            count[id[gene[left]]]++;
            left++;
        }
    }

    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string gene;
    getline(cin, gene);

    int result = steadyGene(gene);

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
