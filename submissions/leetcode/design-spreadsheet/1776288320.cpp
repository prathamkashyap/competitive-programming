#include <unordered_map>
#include <string>
#include <cctype>

using namespace std;

class Spreadsheet {
private:
    unordered_map<string, int> sheet;

    int getToken(const string& token) {
        if (isdigit(token[0])) {
            return stoi(token);
        } else {
            return sheet.count(token) ? sheet[token] : 0;
        }
    }
public:
    Spreadsheet(int n) {
        // rows parameter unused because columns fixed and we lazily store
    }

    void setCell(const string& cell, int val) {
        sheet[cell] = val;
    }

    void resetCell(const string& cell) {
        sheet[cell] = 0;
    }

    int getValue(const string& formula) {
        // Formula format: =X+Y
        int plusPos = formula.find('+');
        string left = formula.substr(1, plusPos-1);
        string right = formula.substr(plusPos+1);

        return getToken(left) + getToken(right);
    }
};
