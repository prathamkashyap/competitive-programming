/*
-------------------------------------------------------
Problem 3863. Minimum Operations to Sort a String

Approach : Greedy + Case Analysis
Pattern  : Strings

Time      : O(n)
Aux Space : O(1)

Key Insight:
The answer depends on the positions of the minimum
and maximum characters.

Already sorted -> 0
Unsorted length 2 -> -1
Minimum at start or maximum at end -> 1
Minimum or maximum in the interior -> 2
Otherwise -> 3

-------------------------------------------------------
*/

class Solution {
    public int minOperations(String s) {
        int n = s.length();
        boolean sorted = true;

        for (int i = 1; i < n; i++) {
            if (s.charAt(i - 1) > s.charAt(i)) {
                sorted = false;
                break;
            }
        }

        if (sorted) {
            return 0;
        }

        if (n == 2) {
            return -1;
        }

        char mn = 'z';
        char mx = 'a';

        for (int i = 0; i < n; i++) {
            mn = (char) Math.min(mn, s.charAt(i));
            mx = (char) Math.max(mx, s.charAt(i));
        }

        if (s.charAt(0) == mn || s.charAt(n - 1) == mx) {
            return 1;
        }

        for (int i = 1; i < n - 1; i++) {
            char c = s.charAt(i);

            if (c == mn || c == mx) {
                return 2;
            }
        }

        return 3;
    }
}