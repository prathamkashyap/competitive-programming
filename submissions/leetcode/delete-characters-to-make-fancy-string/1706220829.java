class Solution {
    public String makeFancyString(String s) {
        StringBuilder result = new StringBuilder();
        
        for (char c : s.toCharArray()) {
            if (result.length() >= 2 && result.charAt(result.length() - 1) == c && result.charAt(result.length() - 2) == c) {
                continue;
            }
            result.append(c);
        }
        
        return result.toString();
    }
}