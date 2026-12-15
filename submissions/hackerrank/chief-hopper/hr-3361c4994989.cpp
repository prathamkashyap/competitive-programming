#include <iostream>
#include <vector>

using namespace std;

int chiefHopper(const vector<int>& arr) {
    long long needed = 0;
    for (int i = static_cast<int>(arr.size()) - 1; i >= 0; --i) {
        needed = (needed + static_cast<long long>(arr[i]) + 1) / 2;
    }
    return static_cast<int>(needed);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    cout << chiefHopper(arr) << '\n';
    return 0;
}
