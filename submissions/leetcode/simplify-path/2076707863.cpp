class Solution {
public:
    string simplifyPath(string path) {
        vector<string> st;
        string curr;

        path += '/';

        for (char ch : path) {
            if (ch == '/') {

                if (curr == "" || curr == ".") {}
                else if (curr == "..") {
                    if (!st.empty())
                        st.pop_back();
                }
                else {
                    st.push_back(curr);
                }

                curr.clear();
            }
            else {
                curr += ch;
            }
        }

        if (st.empty())
            return "/";

        string ans;

        for (string &dir : st)
            ans += "/" + dir;

        return ans;
    }
};