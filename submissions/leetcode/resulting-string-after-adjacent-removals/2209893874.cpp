#include <string>
#include <cmath>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        string stack;
        for (char ch : s) {
            if (!stack.empty()) {
                int diff = abs(stack.back() - ch);
                if (diff == 1 || diff == 25) {
                    stack.pop_back();
                    continue;
                }
            }
            stack.push_back(ch);
        }
        return stack;
    }
};