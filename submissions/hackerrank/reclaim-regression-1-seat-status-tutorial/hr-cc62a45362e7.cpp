#include <iostream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

vector<tuple<int, int, int, string>> build_test_cases() {
    vector<tuple<int, int, int, string>> cases;

    cases.push_back(make_tuple(10, 40, 30, "RECLAIMABLE"));
    cases.push_back(make_tuple(10, 39, 30, "ACTIVE"));

    return cases;
}

int main() {
    vector<tuple<int, int, int, string>> cases = build_test_cases();

    cout << "[";
    for (size_t i = 0; i < cases.size(); ++i) {
        if (i) cout << ",";
        cout << "{\"last_active_on\":" << get<0>(cases[i])
             << ",\"today\":" << get<1>(cases[i])
             << ",\"inactive_days\":" << get<2>(cases[i])
             << ",\"expect\":\"" << get<3>(cases[i]) << "\"}";
    }
    cout << "]" << endl;

    return 0;
}
