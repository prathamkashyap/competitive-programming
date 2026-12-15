#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // canReplace[oldChar][newChar] indicates a valid single-step replacement
        bool canReplace[128][128] = {};
        for (const auto& m : mappings) {
            canReplace[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Try every starting position i in s where sub can fit
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                char sChar = s[i + j];
                char subChar = sub[j];
                if (sChar != subChar &&
                    !canReplace[static_cast<unsigned char>(subChar)][static_cast<unsigned char>(sChar)]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return true;
            }
        }

        return false;
    }
};
