class Solution {
public:
    int findLucky(vector<int>& arr) {
        unordered_map<int, int> count;
        for (int num : arr) {
            count[num]++;
        }
        
        int lucky = -1;
        for (auto& p : count) {
            int num = p.first;
            int freq = p.second;
            if (num == freq) {
                lucky = max(lucky, num);
            }
        }
        
        return lucky;
    }
};