class Solution {
public:
    int arrayNesting(vector<int>& nums) {
        int n = nums.size();
        
        vector<int> hash(n,0);
        int maxLen = 0;

        // s[0] = nums[0];
        // s[1] = nums[s[0]];
        // s[2] = nums[s[1]];
        // ...
        
        for (int i=0; i<n; ++i){
            if (hash[i] == 0){
                int start = nums[i], count = 0;

                while (hash[start] == 0){
                    hash[start] = 1;
                    start = nums[start];
                    ++count;
                }
                maxLen = max(maxLen, count);
            }
        }
        return maxLen;
    }
};