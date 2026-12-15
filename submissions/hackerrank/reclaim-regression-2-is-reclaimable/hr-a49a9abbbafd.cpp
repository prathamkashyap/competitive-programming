#include <iostream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

vector<tuple<int, int, int, int, int, bool>> build_test_cases() {
    vector<tuple<int, int, int, int, int, bool>> cases;

    cases.push_back(make_tuple(0, 10, 40, 30, 7, true));
    cases.push_back(make_tuple(0, 11, 40, 30, 7, false));
    cases.push_back(make_tuple(33, 33, 40, 7, 7, true));
    cases.push_back(make_tuple(35, 35, 40, 3, 7, false));
    cases.push_back(make_tuple(0, 35, 40, 5, 7, true));
    cases.push_back(make_tuple(0, -1, 40, 30, 7, true));
    cases.push_back(make_tuple(25, -1, 40, 20, 7, false));

    return cases;
}

int main() {
    vector<tuple<int, int, int, int, int, bool>> cases = build_test_cases();
    cout << "[";
    for (size_t i = 0; i < cases.size(); ++i) {
        if (i) cout << ",";
        cout << "{\"assigned_on\":" << get<0>(cases[i])
             << ",\"last_active_on\":" << get<1>(cases[i])
             << ",\"today\":" << get<2>(cases[i])
             << ",\"inactive_days\":" << get<3>(cases[i])
             << ",\"grace_days\":" << get<4>(cases[i])
             << ",\"expect\":" << (get<5>(cases[i]) ? "true" : "false") << "}";
    }
    cout << "]" << endl;
    return 0;
}
