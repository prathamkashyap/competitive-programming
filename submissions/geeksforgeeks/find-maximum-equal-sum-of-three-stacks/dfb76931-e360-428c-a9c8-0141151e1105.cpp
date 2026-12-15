class Solution {
public:
    int maxEqualSum(vector<int>& s1, vector<int>& s2, vector<int>& s3) {
        long long a = accumulate(s1.begin(), s1.end(), 0LL);
        long long b = accumulate(s2.begin(), s2.end(), 0LL);
        long long c = accumulate(s3.begin(), s3.end(), 0LL);
        size_t i = 0, j = 0, k = 0;

        while (!(a == b && b == c)) {
            if (i == s1.size() || j == s2.size() || k == s3.size()) return 0;
            long long mx = max({a, b, c});
            if (a == mx) a -= s1[i++];
            else if (b == mx) b -= s2[j++];
            else c -= s3[k++];
        }
        return (int)a;
    }
};