class Solution {
public:
    int countSymmetricIntegers(int low, int high) {
        int count = 0;

        for (int num = low; num <= high; ++num) {
            string s = to_string(num);
            int n = s.length();

            if (n % 2 != 0) continue;

            int mid = n / 2;
            int left = 0, right = 0;
            for (int i = 0; i < mid; ++i) left += s[i] - '0';
            for (int i = mid; i < n; ++i) right += s[i] - '0';

            if (left == right) count++;
        }

        return count;
    }
};
