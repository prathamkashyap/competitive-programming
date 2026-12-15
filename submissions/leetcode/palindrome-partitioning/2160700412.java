class Solution {
    private List<List<String>> ans = new ArrayList<>();
    private List<String> current = new ArrayList<>();

    private boolean isPalindrome(String s, int left, int right) {
        while (left < right) {
            if (s.charAt(left) != s.charAt(right))
                return false;

            left++;
            right--;
        }

        return true;
    }

    private void dfs(String s, int start) {
        if (start == s.length()) {
            ans.add(new ArrayList<>(current));
            return;
        }

        for (int end = start; end < s.length(); end++) {
            if (!isPalindrome(s, start, end))
                continue;

            current.add(s.substring(start, end + 1));

            dfs(s, end + 1);

            current.remove(current.size() - 1);
        }
    }

    public List<List<String>> partition(String s) {
        dfs(s, 0);
        return ans;
    }
}