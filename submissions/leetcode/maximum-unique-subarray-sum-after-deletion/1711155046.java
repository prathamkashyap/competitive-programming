import java.util.*;
class Solution {
    public int maxSum(int[] nums) {
        int mx = Arrays.stream(nums).max().getAsInt();
        if (mx <= 0) return mx;
        Set<Integer> set = new HashSet<>();
        for (int num : nums) set.add(num);
        int sum = 0;
        for (int num : set) sum += Math.max(0, num);
        return sum;
    }
}
