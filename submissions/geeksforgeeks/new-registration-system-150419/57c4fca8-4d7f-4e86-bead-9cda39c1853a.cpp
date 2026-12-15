class Solution {
public:
    vector<string> generateUsernames(vector<string>& arr) {
        unordered_set<string> reserved(arr.begin(), arr.end());
        unordered_set<string> used;
        unordered_map<string, int> nextSuffix;

        vector<string> ans;
        ans.reserve(arr.size());

        for (const string& name : arr) {
            if (!used.count(name)) {
                used.insert(name);
                ans.push_back(name);
            } else {
                int& suffix = nextSuffix[name];

                if (suffix == 0) {
                    suffix = 1;
                }

                string username;

                while (true) {
                    username = name + to_string(suffix);

                    if (!reserved.count(username) && !used.count(username)) {
                        break;
                    }

                    suffix++;
                }

                used.insert(username);
                ans.push_back(username);
                suffix++;
            }
        }

        return ans;
    }
};