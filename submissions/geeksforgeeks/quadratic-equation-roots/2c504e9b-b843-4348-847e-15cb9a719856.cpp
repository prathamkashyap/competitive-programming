class Solution {
public:
    vector<int> quadraticRoots(int a, int b, int c) {
        long long d = 1LL * b * b - 4LL * a * c;

        if (d < 0)
            return {-1};

        double sqrtD = sqrt(d);
        int r1 = floor((-b + sqrtD) / (2.0 * a));
        int r2 = floor((-b - sqrtD) / (2.0 * a));

        if (r1 < r2)
            swap(r1, r2);

        return {r1, r2};
    }
};