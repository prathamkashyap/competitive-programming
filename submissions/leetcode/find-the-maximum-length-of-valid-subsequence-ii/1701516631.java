class Solution {
    public int maximumLength(int[] nums, int k) {
        int maxLen = 0;
        
        for (int target = 0; target < k; target++) {
            Map<Integer, Integer> dp = new HashMap<>();
            for (int num : nums) {
                int mod = num % k;
                int prevMod = (target - mod + k) % k;
                
                if (dp.containsKey(prevMod)) {
                    dp.put(mod, Math.max(dp.getOrDefault(mod, 0), dp.get(prevMod) + 1));
                } else {
                    dp.put(mod, Math.max(dp.getOrDefault(mod, 0), 1));
                }
            }
            
            for (int value : dp.values()) {
                maxLen = Math.max(maxLen, value);
            }
        }
        
        return maxLen;
    }
}