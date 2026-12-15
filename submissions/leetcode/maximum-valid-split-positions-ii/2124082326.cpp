class Solution {
public:
    int maxValidSplits(vector<int>& nums) {
        int n = nums.size();
    
        vector<int> pref(n), suff(n);
        pref[0] = nums[0];
        for (int i = 1; i < n; ++i) {
            pref[i] = gcd(pref[i - 1], nums[i]);
        }
        
        suff[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; --i) {
            suff[i] = gcd(suff[i + 1], nums[i]);
        }
        
        int total_gcd = pref[n - 1];
        
        int L = n - 1;
        for (int i = 0; i < n; ++i) {
            if (pref[i] == total_gcd) {
                L = i;
                break;
            }
        }
        
        int R = 0;
        for (int i = n - 1; i >= 0; --i) {
            if (suff[i] == total_gcd) {
                R = i;
                break;
            }
        }
        
        int max_score = max(0, R - L);

        vector<int> critical;
        for (int k = 0; k < n; ++k) {
            int left = (k == 0) ? 0 : pref[k - 1];
            int right = (k == n - 1) ? 0 : suff[k + 1];
            int gk = gcd(left, right);
            
            if (gk > total_gcd) {
                critical.push_back(k);
            }
        }
        
        for (int k : critical) {
            vector<int> arr;
            arr.reserve(n - 1);
            for (int j = 0; j < n; ++j) {
                if (j != k) arr.push_back(nums[j]);
            }
            
            int m = n - 1;
            if (m <= 1) continue;
            
            vector<int> pref_arr(m), suff_arr(m);
            pref_arr[0] = arr[0];
            for (int i = 1; i < m; ++i) {
                pref_arr[i] = gcd(pref_arr[i - 1], arr[i]);
            }
            
            suff_arr[m - 1] = arr[m - 1];
            for (int i = m - 2; i >= 0; --i) {
                suff_arr[i] = gcd(suff_arr[i + 1], arr[i]);
            }
            
            int gk = pref_arr[m - 1];
            
            int l = 0;
            while (l < m && pref_arr[l] != gk) l++;
            
            int r = m - 1;
            while (r >= 0 && suff_arr[r] != gk) r--;
        
            max_score = max(max_score, max(0, r - l));
        }
        
        return max_score;
    }
};