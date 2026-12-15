

    public static String getSmallestAndLargest(String s, int k) { 
        // Complete the function
        // 'smallest' must be the lexicographically smallest substring of length 'k'
        // 'largest' must be the lexicographically largest substring of length 'k'
        
        String smallest = s.substring(0, k);
        String largest = s.substring(0, k);
        
        for(int i=1; i <= s.length() - k; i++) {
            String subString = s.substring(i, i + k);
            if (subString.compareTo(smallest) < 0) {
                smallest = subString;
            }
            if (subString.compareTo(largest) > 0) {
                largest = subString;
            }
        }
        
        return smallest + "\n" + largest;
    }

