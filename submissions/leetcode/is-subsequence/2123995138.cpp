class Solution {
public:
    bool isSubsequence(string s, string t) {
        int size = t.size();
        int sub_size = s.size();
        int j=0;

        if (s == "" && t == "") return true;
        
        for (int i=0; i<size; i++) {
            if (t[i] == s[j])
                j++;

            if (j == sub_size)
                return true;
        }

        return false;
    }
};