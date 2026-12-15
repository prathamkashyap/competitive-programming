class Solution {
    public int[] twoSum(int[] nums, int target) {
        int[] ans = new int[2];
        int size = nums.length;
        for (int i=0; i<size; i++) {
            for (int j=i+1; j<size; j++) {
                if ((nums[i]+nums[j]) == target) {
                    ans[0] = i;
                    ans[1] = j;
                }
                if ((ans[0] != 0) || (ans[1] != 0)) return ans;
            }
        }
        return ans;
    }
}