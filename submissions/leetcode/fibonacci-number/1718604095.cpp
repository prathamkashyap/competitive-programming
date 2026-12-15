class Solution {
public:
    int fib(int n) {
        if (n == 0) return 0;
        if (n == 1 || n == 2) return 1;

        int a = 1, b = 1, nextTerm = 0;
        for (int i = 3; i <= n; i++) {
            nextTerm = a + b;
            a = b;
            b = nextTerm;
        }
        return nextTerm;
    }
};
