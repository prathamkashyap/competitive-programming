class Solution {
public:
    void sortColors(vector<int>& nums) {
        int len = nums.size();
        vector<int> hash(3);

        for (int i=0; i<len; i++) {
            hash[nums[i]]++;
        }

        int cnt = 0, it = 0;
        while(cnt != 3) {
            while (hash[cnt] != 0) {
                nums[it++] = cnt;
                hash[cnt]--;
            }
            cnt++;
        }
        return;
    }
};