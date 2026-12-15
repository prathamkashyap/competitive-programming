class Solution {
public:
    long long coloredCells(int n) {
        // if (n==1) return 1;
        // else {
            long long sum=0;
            for (int i=1; i<=2*n-1; i++) {
                if (i%2 == 1) sum+=i;
            }
            sum = 2*sum-(2*n-1);
            return sum;
        // }
    }
};