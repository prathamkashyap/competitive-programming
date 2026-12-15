#include <string>

using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        int n = static_cast<int>(s.size());
        for (int i = 1; i < n; i += 2) {
            s[i] = static_cast<char>(s[i - 1] + (s[i] - '0'));
        }
        return s;
    }
};
