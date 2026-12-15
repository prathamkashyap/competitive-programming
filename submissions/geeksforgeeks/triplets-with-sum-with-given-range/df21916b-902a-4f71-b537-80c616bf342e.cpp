class Solution {
  public:
  long long countLessEqual(vector<int> &arr, long long x) {
    int n = arr.size();
    long long count = 0;
    
    for (int i=0; i<n-2; i++) {
        int l = i + 1;
        int r = n - 1;
        
        while (l < r) {
            long long sum = 1LL * arr[i] + arr[l] + arr[r];
            
            if (sum <= x) {
                count += r - l;
                l++;
            } else {
                r--;
            }
        }
    }
    
    return count;
  }
  
  int countTriplets(vector<int> &arr, int l, int r) {
        // code here
        sort(arr.begin(), arr.end());
        
        return countLessEqual(arr, r) - countLessEqual(arr, l-1);
    }
};