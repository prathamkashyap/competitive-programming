class Solution {
public:
    int getCount(int n) {
        int temp = n;

        while (temp % 2 == 0)
            temp /= 2;

        int divisors = 0;

        for (int i = 1; 1LL * i * i <= temp; i++) {
            if (temp % i == 0) {
                divisors++;

                if (i != temp / i)
                    divisors++;
            }
        }

        return divisors - 1;
    }
};