#include <iostream>
#include <vector>
using namespace std;

// ---------------------------------------------------------------------------
// The engine under test. Shown for reference only: it is commented out here,
// and the grader runs its own copy. Only reclaim_report is spelled out in full
// -- that is the one method this question grades you on.
//
// class ReclaimEngine {
// public:
//     Totals reclaim_report(const vector<Seat>& inventory, const Policy& policy) {
//         Totals t; t.seats = 0; t.spend = 0;
//         for (size_t i = 0; i < inventory.size(); ++i) {
//             map<string, int> p = effective_policy(inventory[i].app, policy);
//             if (!is_reclaimable(inventory[i], policy.today,
//                                 p["inactive_days"], p["grace_days"])) continue;
//             t.seats += 1;
//             t.spend += inventory[i].cost;
//         }
//         return t;
//     }
//
//     string seat_status(int last_active_on, int today, int inactive_days);
//     bool is_reclaimable(const Seat& seat, int today, int inactive_days, int grace_days);
//     Totals reclaim_summary(const vector<Seat>& seats, int today, int inactive_days, int grace_days);
//     map<string, int> effective_policy(const string& app, const Policy& policy);
// };
//
// A case is a list of integer rows; rows after row 0 are tagged 1 or 2:
//     row 0 : { today, default_inactive_days, default_grace_days,
//               expect_seats, expect_spend }
//     seat  : { 1, app, cost, assigned_on, last_active_on }   (-1 = never used)
//     over  : { 2, app, has_inactive, inactive_days, has_grace, grace_days }
// ---------------------------------------------------------------------------


vector<vector<vector<int> > > build_test_cases() {
    vector<vector<vector<int> > > cases;

    // Case 0: basic policy override
    cases.push_back({
        {60, 30, 0, 1, 100},
        {1, 0, 100, 0, 10},
        {1, 1, 200, 0, 55}
    });

    // Case 1: different app gets a different inactive threshold
    cases.push_back({
        {60, 30, 0, 1, 200},
        {1, 0, 100, 0, 55},
        {1, 1, 200, 0, 55},
        {2, 1, 1, 5, 0, 0}
    });

    // Case 2: swapped inactive/grace values would change the result
    cases.push_back({
        {60, 5, 8, 1, 100},
        {1, 0, 100, 50, 55}
    });

    // Case 3: multiple seats with mixed reclaimability
    cases.push_back({
        {100, 20, 0, 2, 400},
        {1, 0, 100, 0, 70},
        {1, 1, 200, 90, 95},
        {1, 2, 300, 10, 80}
    });

    // Case 4: never-used seat uses assigned_on
    cases.push_back({
        {50, 20, 0, 1, 200},
        {1, 0, 200, 0, -1},
        {1, 1, 300, 40, -1}
    });

    // Case 5: different apps have different overrides
    cases.push_back({
        {60, 30, 10, 2, 300},
        {1, 0, 100, 50, 50},
        {1, 1, 200, 50, 55},
        {2, 0, 1, 10, 1, 10},
        {2, 1, 1, 5, 1, 10}
    });

    // Case 6: override for another app must not affect this seat
    cases.push_back({
        {60, 30, 0, 1, 100},
        {1, 0, 100, 0, 10},
        {2, 1, 1, 90, 0, 0}
    });

    // Case 7: empty inventory
    cases.push_back({
        {60, 30, 0, 0, 0}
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
