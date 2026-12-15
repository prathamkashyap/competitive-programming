#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. LONG_INTEGER k
 */

vector<int> solve(int n, long k) {
    using ull = unsigned long long;

    if (n == 1)
        return k == 1 ? vector<int>{1} : vector<int>{-1};

    // Even n: exactly two maximal-distance permutations.
    if ((n & 1) == 0) {
        if (k == 1) {
            vector<int> ans;
            ans.reserve(n);

            for (int i = 0; i < n / 2; i++) {
                ans.push_back(n / 2 - i);
                ans.push_back(n - i);
            }

            return ans;
        }

        if (k == 2) {
            vector<int> ans;
            ans.reserve(n);

            for (int i = 0; i < n / 2; i++) {
                ans.push_back(n / 2 + i + 1);
                ans.push_back(i + 1);
            }

            return ans;
        }

        return {-1};
    }

    const ull INF = 4000000000000000000ULL;

    // countSumms[i]:
    // 0, 2, 5, 12, 28, 64, ...
    // Cap once it is larger than anything k can need.
    vector<ull> countSumms(65, 0);

    countSumms[0] = 0;
    countSumms[1] = 2;

    for (int i = 2; i < 65; i++) {
        __int128 value =
            (__int128)2 * countSumms[i - 1] +
            ((__int128)1 << (i - 2));

        countSumms[i] =
            value >= INF ? INF : (ull)value;
    }

    auto pow2 = [&](int e) -> ull {
        if (e >= 62)
            return INF;

        return 1ULL << e;
    };

    int half = n / 2;

    // Convert k to 0-based.
    ull K = (ull)k - 1;

    ull low = (half < (int)countSumms.size())
            ? countSumms[half]
            : INF;

    ull midCount = pow2(half);

    bool flip = false;
    bool middle = false;

    /*
        The maximal-distance permutations for odd n form:

        [side] [middle] [mirror-side]

        with sizes:
        low, 2^half, low
    */

    __int128 middleEnd =
        (__int128)low + midCount;

    __int128 totalEnd =
        (__int128)2 * low + midCount;

    if ((__int128)K < low) {
        // Side region.
    }
    else if ((__int128)K < middleEnd) {
        K -= low;
        middle = true;
    }
    else if ((__int128)K < totalEnd) {
        /*
            Mirror of the first side.
        */
        K = (ull)(totalEnd - 1 - K);
        flip = true;
    }
    else {
        return {-1};
    }

    vector<int> ans(n, 0);

    /*
        Construct the "radius" part.
    */
    auto solveRadius = [&](ull kk, int radius) {
        int left = n - 2 * radius - 1;
        int right = n - 1;
        int start = half + 2;

        for (int i = 0; i < radius; i++) {
            ull p2 = pow2(radius - i - 1);

            if (kk < p2) {
                ans[left] = start + i;
                ans[left + 1] = 2 + i;
                left += 2;
            }
            else {
                kk -= p2;

                ans[right] = start + i;
                ans[right - 1] = 2 + i;
                right -= 2;
            }
        }

        ans[left] = start + radius;
    };

    /*
        Construct a side-region permutation.
    */
    auto solveSide = [&](ull kk) {
        vector<bool> used(n + 2, false);
        int pos = 0;

        while (true) {
            // First side permutation.
            if (kk == 0) {
                ans[pos++] = 1;

                for (int i = half + 1; i > 1; i--) {
                    if (!used[i]) {
                        ans[pos++] = i;
                        ans[pos++] = i + half;
                    }
                }

                return;
            }

            // Second side permutation.
            if (kk == 1) {
                int left = 1;
                int right = half + 2;

                while (pos < n - 1) {
                    while (used[left])
                        left++;

                    while (used[right])
                        right++;

                    ans[pos++] = left++;
                    ans[pos++] = right++;
                }

                ans[pos++] = half + 1;

                return;
            }

            kk -= 2;

            ull p2 = 1;

            for (int i = 0;; i++) {
                /*
                    countSumms[i + 1] is guaranteed to become
                    larger than kk long before i reaches 64.
                */
                if (i + 1 >= (int)countSumms.size())
                    return;

                if (kk < countSumms[i + 1]) {
                    int j = i + 2;

                    ans[pos++] = j;
                    ans[pos++] = j + half;

                    used[j] = true;
                    used[j + half] = true;

                    break;
                }

                kk -= countSumms[i + 1];

                if (kk < p2) {
                    int left = i + 2;
                    int right = half + left + 1;

                    while (true) {
                        while (used[left])
                            left++;

                        if (left == half + 1)
                            break;

                        while (used[right])
                            right++;

                        ans[pos++] = left++;
                        ans[pos++] = right++;
                    }

                    ans[pos++] = left;
                    ans[pos++] = 1;

                    solveRadius(kk, i);

                    return;
                }

                kk -= p2;

                if (p2 < INF / 2)
                    p2 <<= 1;
                else
                    p2 = INF;
            }
        }
    };

    if (middle) {
        ans[0] = half + 1;
        ans[1] = 1;

        /*
            The middle block has 2^half elements and is symmetric.
        */
        ull halfCount = midCount / 2;

        if (K >= halfCount) {
            K = midCount - 1 - K;
            flip = !flip;
        }

        solveRadius(K, half - 1);
    }
    else {
        solveSide(K);
    }

    if (flip) {
        for (int &x : ans)
            x = n + 1 - x;
    }

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        long k = stol(first_multiple_input[1]);

        vector<int> result = solve(n, k);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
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
