class Solution {
public:
    bool isProduct(vector<int>& arr, long long target) {
        unordered_set<long long> seen;

        for (long long x : arr) {
            if (x == 0) {
                if (target == 0 && !seen.empty())
                    return true;
            } else {
                if (target % x == 0) {
                    long long required = target / x;

                    if (seen.count(required))
                        return true;
                }

                if (target == 0 && seen.count(0))
                    return true;
            }

            seen.insert(x);
        }

        return false;
    }
};