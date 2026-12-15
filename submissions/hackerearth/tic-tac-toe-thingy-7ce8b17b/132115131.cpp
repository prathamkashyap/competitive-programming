#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

unordered_map<string, string> states;

bool win(const vector<string>& a, char c) {
    for (int i = 0; i < 3; ++i) {
        if (a[i][0] == c && a[i][1] == c && a[i][2] == c)
            return true;

        if (a[0][i] == c && a[1][i] == c && a[2][i] == c)
            return true;
    }

    if (a[0][0] == c && a[1][1] == c && a[2][2] == c)
        return true;

    if (a[0][2] == c && a[1][1] == c && a[2][0] == c)
        return true;

    return false;
}

string encode(const vector<string>& a) {
    string s;

    for (auto& row : a)
        for (char c : row)
            s += c;

    return s;
}

void dfs(vector<string>& a, char turn) {
    string key = encode(a);

    if (states.count(key))
        return;

    if (win(a, 'X')) {
        states[key] = "X won.";
        return;
    }

    if (win(a, 'O')) {
        states[key] = "O won.";
        return;
    }

    bool full = true;

    for (auto& row : a) {
        for (char c : row) {
            if (c == '.') {
                full = false;
                break;
            }
        }
    }

    if (full) {
        states[key] = "It is a draw.";
        return;
    }

    if (turn == 'X')
        states[key] = "X's turn.";
    else
        states[key] = "O's turn.";

    char next = (turn == 'X' ? 'O' : 'X');

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (a[i][j] == '.') {
                a[i][j] = turn;
                dfs(a, next);
                a[i][j] = '.';
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> a(3);

    for (string& s : a)
        cin >> s;

    vector<string> board(3, "...");

    dfs(board, 'X');

    string key = encode(a);

    if (states.count(key))
        cout << states[key] << '\n';
    else
        cout << "Wait, what?\n";

    return 0;
}