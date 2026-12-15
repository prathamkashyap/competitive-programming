class Solution {
public:
    long long fact[11];

    long long countGoodIntegers(int n, int k) {
        fact[0] = 1;
        for (int i = 1; i <= 10; i++)
            fact[i] = fact[i - 1] * i;

        unordered_set<string> seen;

        int halfLen = (n + 1) / 2;

        long long start = 1;
        for (int i = 1; i < halfLen; i++) start *= 10;

        long long end = start * 10;

        long long ans = 0;

        for (long long firstHalf = start; firstHalf < end; firstHalf++) {
            string left = to_string(firstHalf);

            string right = left;

            if (n & 1)
                right.pop_back();

            reverse(right.begin(), right.end());

            string palStr = left + right;

            long long pal = stoll(palStr);

            if (pal % k != 0)
                continue;

            vector<int> freq(10, 0);

            for (char c : palStr)
                freq[c - '0']++;

            string key;
            for (int x : freq) {
                key += to_string(x);
                key += '#';
            }

            if (seen.count(key))
                continue;

            seen.insert(key);

            ans += countNumbers(freq, n);
        }

        return ans;
    }

private:
    long long permutations(const vector<int>& freq, int total) {
        long long res = fact[total];

        for (int f : freq)
            res /= fact[f];

        return res;
    }

    long long countNumbers(vector<int>& freq, int n) {
        long long total = permutations(freq, n);

        if (freq[0] == 0)
            return total;

        freq[0]--;

        long long leadingZero = permutations(freq, n - 1);

        freq[0]++;

        return total - leadingZero;
    }
};