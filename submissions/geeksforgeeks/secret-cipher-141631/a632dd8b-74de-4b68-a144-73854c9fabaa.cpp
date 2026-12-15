class Solution {
public:
    string compress(string &s) {
        int n = s.size();

        vector<int> lps(n, 0);

        for (int i = 1; i < n; i++) {
            int len = lps[i - 1];

            while (len > 0 && s[i] != s[len])
                len = lps[len - 1];

            if (s[i] == s[len])
                len++;

            lps[i] = len;
        }

        string ans;
        vector<char> st;

        for (int i = n - 1; i > 0; i--) {
            int len = i + 1;

            if (len % 2 == 1) {
                st.push_back(s[i]);
                continue;
            }

            int block = len - lps[i];

            if (lps[i] * 2 >= len &&
                len % block == 0 &&
                (len / block) % 2 == 0) {
                st.push_back('*');
                i = len / 2;
            } else {
                st.push_back(s[i]);
            }
        }

        ans.push_back(s[0]);

        while (!st.empty()) {
            ans.push_back(st.back());
            st.pop_back();
        }

        return ans;
    }
};