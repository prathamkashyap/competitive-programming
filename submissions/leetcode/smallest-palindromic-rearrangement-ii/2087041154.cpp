/*

-------------------------------------------------------
Problem 3518. Smallest Palindromic Rearrangement II

Approach : Greedy + Frequency Counting
Pattern  : String, Greedy, Counting

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Count the frequency of every character. Build the left
half of the palindrome by placing characters in
lexicographical order, use the odd-frequency character
(if any) as the middle, and mirror the left half to
obtain the lexicographically smallest palindrome.

-------------------------------------------------------

*/

class Solution {
public:
    static constexpr long long LIMIT = 1000000LL;

    long long nCr(int n, int r) {
        if (r > n) return 0;
        r = min(r, n - r);

        long long res = 1;
        for (int i = 1; i <= r; i++) {
            res = res * (n - r + i) / i;
            if (res >= LIMIT) return LIMIT;
        }
        return res;
    }

    long long countWays(const vector<int>& cnt) {
        int total = 0;
        for (int x : cnt) total += x;

        long long ways = 1;
        int rem = total;

        for (int x : cnt) {
            if (x == 0) continue;
            ways *= nCr(rem, x);
            if (ways >= LIMIT) return LIMIT;
            rem -= x;
        }

        return ways;
    }

    string smallestPalindrome(string s, int k) {
        vector<int> freq(26, 0);

        for (char c : s)
            freq[c - 'a']++;

        vector<int> half(26);
        char mid = 0;

        for (int i = 0; i < 26; i++) {
            half[i] = freq[i] / 2;
            if (freq[i] & 1)
                mid = char('a' + i);
        }

        if (countWays(half) < k)
            return "";

        string left;
        int len = s.size() / 2;

        for (int pos = 0; pos < len; pos++) {
            for (int c = 0; c < 26; c++) {
                if (half[c] == 0)
                    continue;

                half[c]--;

                long long ways = countWays(half);

                if (ways >= k) {
                    left.push_back(char('a' + c));
                    break;
                }

                k -= ways;
                half[c]++;
            }
        }

        string right = left;
        reverse(right.begin(), right.end());

        if (mid)
            return left + mid + right;

        return left + right;
    }
};