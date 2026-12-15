/*
## Complexity Analysis

**Time Complexity:** `O(n log n + n log M)`
- Constructing `prefixGcd` takes `O(n log M)` due to GCD computations.
- Sorting takes `O(n log n)`.
- Pair formation takes `O(n)`.

**Space Complexity:** `O(n)`
- Extra array `prefixGcd` is used.
*/

class Solution {
public:
    long long findGCD(int a, int b) {
        while (a == 0)
            return b;
        return findGCD(b%a, a);
    }

    long long gcdSum(vector<int>& nums) {
        int n = nums.size();
        int mx = nums[0];

        vector<int> prefixGCD(n);

        for (int i=0; i<n; i++) {
            mx = max(nums[i], mx);
            prefixGCD[i] = findGCD(nums[i], mx);
        }

        sort(prefixGCD.begin(), prefixGCD.end());

        long long ans=0;
        int left = 0;
        int right = n-1;

        while(left < right){
            ans += gcd(prefixGCD[left], prefixGCD[right]);
            left++;
            right--;
        }
        return ans;
    }
};