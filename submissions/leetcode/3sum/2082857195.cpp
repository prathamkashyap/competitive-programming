/*

-------------------------------------------------------
Problem 15. 3Sum

Approach : Sorting + Two Pointers
Pattern  : Array, Two Pointers

Time      : O(n²)
Aux Space : O(1)
Output    : O(ans)

Key Insight:
Sort the array first. Fix one element, then use two
pointers to find two remaining numbers whose sum equals
the negative of the fixed element. Skip duplicate values
for all three positions to avoid duplicate triplets.

-------------------------------------------------------

*/

class Solution{
public:
    vector<vector<int>> threeSum(vector<int> &num){
        int n = num.size();
        vector<vector<int>> ans;
        sort(num.begin(), num.end());
        for(int i=0; i<n; i++){
            if(i>0 && num[i] == num[i-1]) continue;
            int j = i+1;
            int k = n-1;
            while (j<k){
                int sum = num[i] + num[j] + num[k];
                if (sum < 0){
                    j++;
                }
                else if (sum > 0){
                    k--;
                }
                else{
                    vector<int> temp = {num[i], num[j], num[k]};
                    ans.push_back(temp);
                    j++;
                    k--;
                    while(j <= k && num[j] == num[j-1]) j++;
                    while(j <= k && num[k] == num[k+1]) k--;
                }
            }
        }
        return ans;
    }
};