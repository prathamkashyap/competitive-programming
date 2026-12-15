class Solution {
public:
    bool isPossible(vector<int>& arr, int s, int x) {
        vector<long long> seq;
        seq.push_back(s);

        long long sum = s;

        for (int val : arr) {
            long long cur = sum + val;

            if (cur > x)
                break;

            seq.push_back(cur);
            sum += cur;
        }

        long long target = x;

        for (int i = seq.size() - 1; i >= 0; i--) {
            if (seq[i] <= target)
                target -= seq[i];
        }

        return target == 0;
    }
};