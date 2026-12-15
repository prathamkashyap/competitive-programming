class Solution {
public:
    int maxRotateFunction(vector<int>& nums) {
        int maxi=INT_MIN;
        int n=nums.size();
        int sum=0,f0=0,val=0;

        for(int i=0;i<n;i++){
            sum+=nums[i];
            f0+=i*nums[i];
        }

        maxi=max(maxi,f0);

        for(int k=1;k<=n-1;k++){
            val+=f0+sum-(n*nums[n-k]);
            f0=val;
            maxi=max(maxi,val);
            val=0;
        }

        
        return maxi;
    }
};