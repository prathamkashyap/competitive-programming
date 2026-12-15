#include <vector>

using namespace std;

class Solution {
  public:
    bool canSplit(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        if (n < 2) {
            return false;
        }

        long long total_sum = 0;
        for (int x : arr) {
            total_sum += x;
        }

        if (total_sum % 2 != 0) {
            return false;
        }

        long long target = total_sum / 2;
        long long prefix_sum = 0;

        for (int i = 0; i < n - 1; ++i) {
            prefix_sum += arr[i];
            if (prefix_sum == target) {
                return true;
            }
        }

        return false;
    }
};
