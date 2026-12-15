class Solution {
public:
    bool isValid(string s, int target, int sum = 0, int index = 0) {
        if (index == s.size()) return sum == target;
        int num = 0;
        for (int i=index; i<s.size(); i++) {
            num = num*10 + (s[i]-'0');
            if (num + sum > target) break;
            if (isValid(s, target, sum+num, i+1)) return true;
        }
        return false;
    }

    int punishmentNumber(int n) {
        int ans = 0;
        for (int i=0; i<=n; i++) {
            int square = i*i;
            if (isValid(to_string(square), i)) ans += square;
        }
        return ans;
    }
};