class Solution {
public:
    string smallestNumber(string num, long long t) {
        auto [primeCount, isDivisible] = getPrimeCount(t);
        if (!isDivisible) return "-1";

        auto factorCount = getFactorCount(primeCount);
        if (sumValues(factorCount) > (int)num.length())
            return construct(factorCount);

        auto primeCountPrefix = getPrimeCountFromString(num);
        int firstZeroIndex = num.find('0');
        if (firstZeroIndex == string::npos) {
            firstZeroIndex = num.length();
            if (isSubset(primeCount, primeCountPrefix))
                return num;
        }

        for (int i = (int)num.length() - 1; i >= 0; --i) {
            int d = num[i] - '0';
            // Remove contribution of current digit
            primeCountPrefix = subtract(primeCountPrefix, kFactorCounts.at(d));
            int spaceAfter = (int)num.length() - 1 - i;
            if (i > firstZeroIndex) continue;

            for (int bigger = d + 1; bigger <= 9; ++bigger) {
                auto needed = subtract(subtract(primeCount, primeCountPrefix), kFactorCounts.at(bigger));
                auto factorsAfter = getFactorCount(needed);
                if (sumValues(factorsAfter) <= spaceAfter) {
                    int ones = spaceAfter - sumValues(factorsAfter);
                    return num.substr(0, i) + to_string(bigger) + string(ones, '1') + construct(factorsAfter);
                }
            }
        }

        // Need one extra digit
        auto factorsExt = getFactorCount(primeCount);
        return string((int)num.length() + 1 - sumValues(factorsExt), '1') + construct(factorsExt);
    }

private:
    // factors contributed by each digit 0-9
    const unordered_map<int, unordered_map<int, int>> kFactorCounts = {
        {0, {}}, {1, {}}, {2, {{2, 1}}}, {3, {{3, 1}}},
        {4, {{2, 2}}}, {5, {{5, 1}}}, {6, {{2, 1}, {3, 1}}},
        {7, {{7, 1}}}, {8, {{2, 3}}}, {9, {{3, 2}}}
    };

    pair<unordered_map<int, int>, bool> getPrimeCount(long long t) {
        unordered_map<int, int> cnt{{2, 0}, {3, 0}, {5, 0}, {7, 0}};
        for (int p : {2, 3, 5, 7}) {
            while (t % p == 0) {
                t /= p;
                cnt[p]++;
            }
        }
        return {cnt, t == 1};
    }

    unordered_map<int, int> getPrimeCountFromString(const string& s) {
        unordered_map<int, int> cnt{{2, 0}, {3, 0}, {5, 0}, {7, 0}};
        for (char c : s) {
            for (auto& [p, f] : kFactorCounts.at(c - '0'))
                cnt[p] += f;
        }
        return cnt;
    }

    // Convert remaining prime exponents into the smallest multiset of digits 2-9
    unordered_map<int, int> getFactorCount(const unordered_map<int, int>& cnt) {
        int c2 = cnt.at(2), c3 = cnt.at(3), c5 = cnt.at(5), c7 = cnt.at(7);
        int c8 = c2 / 3; c2 %= 3;
        int c9 = c3 / 2; c3 %= 2;
        int c4 = c2 / 2; c2 %= 2;
        int c6 = 0;
        if (c2 == 1 && c3 == 1) { c2 = c3 = 0; c6 = 1; }
        if (c3 == 1 && c4 == 1) { c2 = 1; c6 = 1; c3 = c4 = 0; }
        return {{2, c2}, {3, c3}, {4, c4}, {5, c5}, {6, c6}, {7, c7}, {8, c8}, {9, c9}};
    }

    string construct(const unordered_map<int, int>& factors) {
        string res;
        for (int d = 2; d <= 9; ++d)
            res += string(factors.at(d), '0' + d);
        return res;
    }

    bool isSubset(const unordered_map<int, int>& a, const unordered_map<int, int>& b) {
        for (auto& [k, v] : a)
            if (b.at(k) < v) return false;
        return true;
    }

    unordered_map<int, int> subtract(unordered_map<int, int> a, const unordered_map<int, int>& b) {
        for (auto& [k, v] : b)
            a[k] = max(0, a[k] - v);
        return a;
    }

    int sumValues(const unordered_map<int, int>& m) {
        int s = 0;
        for (auto& [_, v] : m) s += v;
        return s;
    }
};

/*

-------------------------------------------------------
Problem 3348. Smallest Divisible Digit Product II

Approach : Greedy + Prime Factorization + Backtracking
Pattern  : Greedy, Math, String

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Factorize t into powers of 2, 3, 5, and 7. If any other
prime factor exists, the answer is impossible. Then
construct the lexicographically smallest number greater
than or equal to num whose digit-product supplies the
required prime exponents. Build greedily while using
feasibility checks and backtracking when necessary.

-------------------------------------------------------

*/