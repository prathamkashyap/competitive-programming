class Solution {
public:
    bool palindromePair(vector<string>& arr) {
        unordered_map<string, vector<int>> mp;

        for (int i = 0; i < (int)arr.size(); i++) {
            mp[arr[i]].push_back(i);
        }

        auto isPalindrome = [&](const string& s, int left, int right) {
            while (left < right) {
                if (s[left] != s[right]) {
                    return false;
                }

                left++;
                right--;
            }

            return true;
        };

        auto exists = [&](const string& s, int index) {
            auto it = mp.find(s);

            if (it == mp.end()) {
                return false;
            }

            for (int j : it->second) {
                if (j != index) {
                    return true;
                }
            }

            return false;
        };

        for (int i = 0; i < (int)arr.size(); i++) {
            const string& s = arr[i];
            int n = s.size();

            for (int j = 0; j <= n; j++) {
                if (isPalindrome(s, 0, j - 1)) {
                    string suffix = s.substr(j);
                    reverse(suffix.begin(), suffix.end());

                    if (exists(suffix, i)) {
                        return true;
                    }
                }

                if (j < n && isPalindrome(s, j, n - 1)) {
                    string prefix = s.substr(0, j);
                    reverse(prefix.begin(), prefix.end());

                    if (exists(prefix, i)) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
};