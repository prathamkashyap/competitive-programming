#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int Q;
    cin >> Q;

    string text;
    vector<string> history;

    while (Q--) {
        int type;
        cin >> type;

        if (type == 1) {
            string w;
            cin >> w;
            history.push_back(text);
            text += w;
        }
        else if (type == 2) {
            int k;
            cin >> k;
            history.push_back(text);
            text.erase(text.size() - k);
        }
        else if (type == 3) {
            int k;
            cin >> k;
            cout << text[k - 1] << '\n';
        }
        else if (type == 4) {
            text = history.back();
            history.pop_back();
        }
    }

    return 0;
}
