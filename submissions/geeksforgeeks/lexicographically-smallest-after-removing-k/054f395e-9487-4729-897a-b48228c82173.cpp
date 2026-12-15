class Solution {
public:
    string lexicographicallySmallest(string &s, int k) {
        int n = s.size();

        // Correct k based on whether n is a power of 2.
        if ((n & (n - 1)) == 0)
            k /= 2;
        else
            k *= 2;

        // Cannot remove k characters and leave a non-empty string.
        if (k >= n)
            return "-1";

        string ans;
        ans.reserve(n);

        for (char c : s) {
            while (!ans.empty() && k > 0 && ans.back() > c) {
                ans.pop_back();
                k--;
            }
            ans.push_back(c);
        }

        // Remove any remaining characters from the end.
        ans.resize(ans.size() - k);

        if (ans.empty())
            return "-1";

        return ans;
    }
};