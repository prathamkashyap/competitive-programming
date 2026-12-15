#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

vector<int> parseInts(string str) {
    vector<int> result;
    stringstream ss(str);
    int num;
    char ch;

    while (ss >> num) {
        result.push_back(num);
        ss >> ch;  // Discard the comma
    }

    return result;
}

int main() {
    string str;
    cin >> str;

    vector<int> integers = parseInts(str);

    for (int num : integers) {
        cout << num << endl;
    }

    return 0;
}
