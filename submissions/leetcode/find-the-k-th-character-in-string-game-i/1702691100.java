class Solution {
    public char kthCharacter(int k) {
        StringBuilder s = new StringBuilder("a");
        
        while (s.length() < k) {
            StringBuilder nextPart = new StringBuilder();
            for (int i = 0; i < s.length(); i++) {
                nextPart.append((char)(s.charAt(i) + 1));
            }
            s.append(nextPart);
        }
        
        return s.charAt(k - 1);
    }
}