class Solution {
public:
    int minOperation(int n) {
        int operations = 0;

        while (n > 0) {
            if (n & 1)
                operations++;

            n >>= 1;

            if (n > 0)
                operations++;
        }

        return operations;
    }
};