class Solution {
public:
    vector<int> replaceNonCoprimes(vector<int>& nums) {
        vector<int> stack;
        for (int num : nums) {
            stack.push_back(num);
            // Keep merging as long as we have non-coprime pair at the end of stack
            while (stack.size() > 1) {
                int a = stack[stack.size() - 1];
                int b = stack[stack.size() - 2];
                int g = gcd(a, b);
                if (g == 1) break;
                stack.pop_back();
                stack.back() = (1LL * a * b) / g;  // Use long long to avoid overflow
            }
        }
        return stack;
    }
};