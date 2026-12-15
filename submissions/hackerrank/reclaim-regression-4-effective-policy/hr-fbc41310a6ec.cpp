#include <iostream>
#include <vector>
using namespace std;

// ---------------------------------------------------------------------------
// The engine under test. Shown for reference only: it is commented out here,
// and the grader runs its own copy. Only effective_policy is spelled out in
// full -- that is the one method this question grades you on.
//
// class ReclaimEngine {
// public:
//     map<string, int> effective_policy(const string& app, const Policy& policy) {
//         map<string, int> eff;
//         eff["inactive_days"] = policy.inactive_days;
//         eff["grace_days"] = policy.grace_days;
//         if (policy.overrides.count(app)) {
//             for (kv : policy.overrides.at(app)) eff[kv.first] = kv.second;
//         }
//         return eff;
//     }
//
//     string seat_status(int last_active_on, int today, int inactive_days);
//     bool is_reclaimable(const Seat& seat, int today, int inactive_days, int grace_days);
//     Totals reclaim_summary(const vector<Seat>& seats, int today, int inactive_days, int grace_days);
//     Totals reclaim_report(const vector<Seat>& inventory, const Policy& policy);
// };
//
// A case is a list of integer rows:
//     row 0  : { app, default_inactive, default_grace, expect_inactive, expect_grace }
//     rows 1+: { app, has_inactive, inactive_days, has_grace, grace_days }
// ---------------------------------------------------------------------------

vector<vector<vector<int> > > build_test_cases() {
    vector<vector<vector<int> > > cases;

    // 0. No override -> defaults
    cases.push_back({
        {0, 30, 7, 30, 7}
    });

    // 1. Grace-only override
    cases.push_back({
        {1, 30, 7, 30, 14},
        {1, 0, 0, 1, 14}
    });

    // 2. Inactive-only override
    cases.push_back({
        {2, 30, 7, 45, 7},
        {2, 1, 45, 0, 0}
    });

    // 3. Both values overridden
    cases.push_back({
        {3, 30, 7, 60, 21},
        {3, 1, 60, 1, 21}
    });

    // 4. Override exists for another app -> defaults remain
    cases.push_back({
        {4, 30, 7, 30, 7},
        {5, 1, 60, 1, 21}
    });

    // 5. Multiple apps; only requested app's override applies
    cases.push_back({
        {6, 100, 20, 250, 20},
        {1, 1, 200, 1, 40},
        {6, 1, 250, 0, 0},
        {8, 0, 0, 1, 35}
    });

    // 6. Override sets neither field -> defaults
    cases.push_back({
        {7, 80, 15, 80, 15},
        {7, 0, 0, 0, 0}
    });

    // 7. Both values overridden
    cases.push_back({
        {9, 1, 90, 365, 0},
        {9, 1, 365, 1, 0}
    });

    // 8. Grace overridden to zero
    cases.push_back({
        {5, 25, 30, 25, 0},
        {5, 0, 0, 1, 0}
    });

    // 9. Inactive overridden to minimum
    cases.push_back({
        {8, 200, 45, 1, 45},
        {8, 1, 1, 0, 0}
    });

    return cases;
}


// ---- read-only: hands your cases to the grader --------------------------
int main() {
    vector<vector<vector<int> > > cases = build_test_cases();
    cout << "[";
    for (size_t c = 0; c < cases.size(); ++c) {
        if (c) cout << ",";
        cout << "[";
        for (size_t r = 0; r < cases[c].size(); ++r) {
            if (r) cout << ",";
            cout << "[";
            for (size_t v = 0; v < cases[c][r].size(); ++v) {
                if (v) cout << ",";
                cout << cases[c][r][v];
            }
            cout << "]";
        }
        cout << "]";
    }
    cout << "]" << endl;
    return 0;
}
