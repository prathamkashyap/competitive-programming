class Solution {
public:
    bool areAlmostEqual(string s1, string s2) {
        if (s1 == s2) return true;
        vector<pair<char, char>> diff;

        for(int i=0; i<s1.length(); i++){
            if(s1[i] != s2[i]) {
                diff.push_back({s1[i], s2[i]});
            }
        }
        return diff.size() == 2 && diff[0].first == diff[1].second && diff[0].second == diff[1].first;
    }
};