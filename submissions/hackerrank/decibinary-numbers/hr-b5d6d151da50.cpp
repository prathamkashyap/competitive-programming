#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'decibinaryNumbers' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts LONG_INTEGER x as parameter.
 */

long decibinaryNumbers(long x) {
    const int MAXV = 300000;
    const int DIG = 20;

    static bool done = false;
    static long long dp[DIG + 1][MAXV + 1];
    static long long pref[MAXV + 1];

    if (!done) {
        done = true;

        /*
         * dp[d][v] =
         * number of ways to represent v using positions
         * 0 ... d-1.
         *
         * A digit at position p contributes digit * 2^p.
         */
        dp[0][0] = 1;

        for (int d = 1; d <= DIG; d++) {
            int pw = 1 << (d - 1);

            for (int v = 0; v <= MAXV; v++) {
                long long ways = 0;

                for (int digit = 0; digit <= 9; digit++) {
                    int rem = v - digit * pw;

                    if (rem < 0)
                        break;

                    ways += dp[d - 1][rem];

                    // We only need counts up to the query range.
                    if (ways > 4000000000000000000LL)
                        ways = 4000000000000000000LL;
                }

                dp[d][v] = ways;
            }
        }

        /*
         * dp[DIG][v] = number of decibinary numbers whose
         * decimal value is v.
         *
         * pref[v] = number of decibinary numbers representing
         * values 0 ... v.
         */
        pref[0] = dp[DIG][0];

        for (int v = 1; v <= MAXV; v++) {
            pref[v] = pref[v - 1] + dp[DIG][v];

            if (pref[v] > 4000000000000000000LL)
                pref[v] = 4000000000000000000LL;
        }
    }

    /*
     * Find the decimal value whose block contains x.
     */
    int lo = 0;
    int hi = MAXV;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (pref[mid] >= x)
            hi = mid;
        else
            lo = mid + 1;
    }

    int value = lo;

    long long pos = x;

    if (value > 0)
        pos -= pref[value - 1];

    /*
     * Construct the pos-th decibinary number representing
     * 'value', in increasing numerical order.
     *
     * Higher decimal digit corresponds to higher power of 2.
     */
    long long answer = 0;
    int remaining = value;

    for (int d = DIG; d >= 1; d--) {
        int pw = 1 << (d - 1);

        for (int digit = 0; digit <= 9; digit++) {
            int contribution = digit * pw;

            if (contribution > remaining)
                break;

            int rem = remaining - contribution;

            /*
             * Number of ways to fill the lower d-1 positions.
             */
            long long ways = dp[d - 1][rem];

            if (pos > ways) {
                pos -= ways;
            } else {
                answer = answer * 10 + digit;
                remaining = rem;
                break;
            }
        }
    }

    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string x_temp;
        getline(cin, x_temp);

        long x = stol(ltrim(rtrim(x_temp)));

        long result = decibinaryNumbers(x);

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
