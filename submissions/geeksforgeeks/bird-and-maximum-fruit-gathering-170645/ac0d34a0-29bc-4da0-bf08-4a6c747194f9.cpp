class Solution {
  public:
    int maxFruits(vector<int>& arr, int m) {
        int n = arr.size();
        int sum = 0;
        
        for (int i=0; i<m; i++) {
            sum += arr[i];
        }
        
        int ans = sum;
        
        for(int i=m; i<n+m; i++) {
            sum += arr[i % n];
            sum -= arr[(i-m) % n];
            ans = max(ans, sum);
        }
        
        return ans;
    }
};