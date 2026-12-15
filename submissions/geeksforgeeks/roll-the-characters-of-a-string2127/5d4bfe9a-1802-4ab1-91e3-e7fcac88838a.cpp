class Solution {
public:
    string findRollOut(string& s, vector<int>& roll) {
        int n = s.size();
        vector<int> diff(n + 1, 0);

        for (int x : roll)
            diff[x - 1]++;

        int shifts = 0;

        for (int i = n - 1; i >= 0; i--) {
            shifts = (shifts + diff[i]) % 26;
            s[i] = 'a' + (s[i] - 'a' + shifts) % 26;
        }

        return s;
    }
};