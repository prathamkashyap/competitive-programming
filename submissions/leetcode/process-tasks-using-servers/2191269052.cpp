class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        using ll = long long;
        using Server = pair<int, int>;
        using BusyServer = pair<ll, int>;

        priority_queue<
            Server,
            vector<Server>,
            greater<Server>
        > available;

        priority_queue<
            BusyServer,
            vector<BusyServer>,
            greater<BusyServer>
        > busy;

        int n = servers.size();
        int m = tasks.size();

        for (int i = 0; i < n; i++) {
            available.push({servers[i], i});
        }

        vector<int> ans(m);
        ll time = 0;

        for (int i = 0; i < m; i++) {
            time = max(time, (ll)i);

            if (available.empty()) {
                time = max(time, busy.top().first);
            }

            while (!busy.empty() && busy.top().first <= time) {
                auto [finishTime, index] = busy.top();
                busy.pop();

                available.push({servers[index], index});
            }

            auto [weight, index] = available.top();
            available.pop();

            ans[i] = index;

            busy.push({time + tasks[i], index});
        }

        return ans;
    }
};