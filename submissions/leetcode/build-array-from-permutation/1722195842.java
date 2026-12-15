class Solution {
    public int[] buildArray(int[] nums) {
        int size = nums.length;
        int[] copy = new int[size];
        for (int i=0; i<size; i++) {
            copy[i] = nums[nums[i]];
        }
        return copy;
    }
}