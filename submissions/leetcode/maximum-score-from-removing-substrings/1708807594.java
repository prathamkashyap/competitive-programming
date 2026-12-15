class Solution {
    public int maximumGain(String s, int x, int y) {
        if (x < y)
            return maximumGain(new StringBuilder(s).reverse().toString(), y, x);

        int res = 0;
        StringBuilder t = new StringBuilder();
        for (char c : s.toCharArray()) {
            int n = t.length();
            if (n > 0 && t.charAt(n - 1) == 'a' && c == 'b') {
                t.deleteCharAt(n - 1);
                res += x;
            } else {
                t.append(c);
            }
        }

        StringBuilder u = new StringBuilder();
        for (int i = 0; i < t.length(); ++i) {
            char c = t.charAt(i);
            int n = u.length();
            if (n > 0 && u.charAt(n - 1) == 'b' && c == 'a') {
                u.deleteCharAt(n - 1);
                res += y;
            } else {
                u.append(c);
            }
        }
        return res;
    }
}
