/*
-------------------------------------------------------
Problem 1071. Greatest Common Divisor of Strings

Approach : String GCD + Euclidean Algorithm
Pattern  : Mathematical / String Matching

Time      : O(m + n)
Aux Space : O(m + n)

Key Insight:
A string can divide another string if the larger string
can be formed by repeatedly concatenating the smaller
string.

For two strings to have a common divisor, they must satisfy:

    str1 + str2 == str2 + str1

If this condition holds, the length of the greatest common
divisor string is:

    gcd(str1.length(), str2.length())

Therefore, return the prefix of that length.

-------------------------------------------------------
*/

class Solution {
public:
    string gcdOfStrings(string str1, string str2) {
        if (str1 + str2 != str2 + str1)
            return "";

        int len = gcd(str1.size(), str2.size());

        return str1.substr(0, len);
    }
};