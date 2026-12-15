class Solution {
    public String smallestPalindrome(String s) {
        int[] cnt = new int[26];
        for (char c : s.toCharArray()) {
            cnt[c - 'a']++;
        }

        StringBuilder left = new StringBuilder();
        String mid = "";

        for (char c = 'a'; c <= 'z'; c++) {
            int idx = c - 'a';
            int half = cnt[idx] / 2;
            for (int i = 0; i < half; i++) {
                left.append(c);
            }
            if (cnt[idx] % 2 == 1)
                mid = String.valueOf(c);
        }

        String leftStr = left.toString();
        return leftStr + mid + new StringBuilder(leftStr).reverse().toString();
    }
}