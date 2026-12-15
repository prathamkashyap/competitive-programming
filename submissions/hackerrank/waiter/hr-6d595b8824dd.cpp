#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'waiter' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY number
 *  2. INTEGER q
 */

vector<int> primes = {2};

int getIprime(int Ith) {
    for (int i = primes.back() + 1; (int)primes.size() - 1 <= Ith; i++) {
        bool isPrime = true;

        for (int j = i / 2; j >= 2; j--) {
            if (i % j == 0) {
                isPrime = false;
                break;
            }
        }

        if (isPrime)
            primes.push_back(i);
    }

    return primes[Ith];
}

vector<int> waiter(vector<int> number, int q) {
    vector<int> answers;
    int i = 0;
    vector<bool> picked(number.size(), false);
    bool reverse = false;

    while (i < q) {
        for (int j = 0; j < (int)number.size(); j++) {
            int index = j;

            if (reverse)
                index = number.size() - 1 - j;

            if (number[index] % getIprime(i) == 0 && !picked[index]) {
                answers.push_back(number[index]);
                picked[index] = true;
            }
        }

        reverse = !reverse;
        i++;
    }

    for (int j = number.size() - 1; j >= 0; j--) {
        int index = j;

        if (reverse)
            index = number.size() - 1 - j;

        if (!picked[index])
            answers.push_back(number[index]);
    }

    return answers;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    string number_temp_temp;
    getline(cin, number_temp_temp);

    vector<string> number_temp = split(rtrim(number_temp_temp));

    vector<int> number(n);

    for (int i = 0; i < n; i++) {
        int number_item = stoi(number_temp[i]);

        number[i] = number_item;
    }

    vector<int> result = waiter(number, q);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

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
