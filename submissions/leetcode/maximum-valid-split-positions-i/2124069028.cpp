class Solution {
public:
    int getScore(const vector<int>& arr) {
        int m = arr.size();

        if (m <= 1) return 0;

        vector<int> pre(m), suf(m);

        pre[0] = arr[0];

        for(int i=1; i<m; ++i) {
            pre[i] = gcd(pre[i-1], arr[i]);
        }

        suf[m-1] = arr[m-1];
        for (int i=m-2; i>=0; --i) {
            suf[i] = gcd(suf[i+1], arr[i]);
        }

        int count = 0;
        for (int i=0; i<m-1; i++) {
            if (pre[i] == suf[i+1]) {
                count++;
            }
        }
        return count;
    }
    
    int maxValidSplits(vector<int>& nums) {
        int n = nums.size();

        int max_score = getScore(nums);

        for (int k=0; k<n; ++k) {
            vector<int> arr;
            arr.reserve(n-1);

            for (int j=0; j<n; j++) {
                if (j != k) {
                    arr.push_back(nums[j]);
                }
            }

            max_score = max(max_score, getScore(arr));
        }
        return max_score;
    }
};