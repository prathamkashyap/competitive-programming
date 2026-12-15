/*

-------------------------------------------------------
Problem 67. Add Binary

Approach : Simulation
Pattern  : String, Two Pointers

Time      : O(max(n, m))
Aux Space : O(1)
Output    : O(max(n, m))

Key Insight:
Traverse both binary strings from right to left while
maintaining a carry. At each step:
- Add corresponding bits and carry.
- Append (sum % 2) to the answer.
- Update carry = sum / 2.
Finally, reverse the result.

-------------------------------------------------------

*/

class Solution {
public:
    string addBinary(string a, string b) {
        int i = a.size() - 1;
        int j = b.size() - 1;
        int carry = 0;

        string result;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;

            if (i >= 0)
                sum += a[i--] - '0';

            if (j >= 0)
                sum += b[j--] - '0';

            result += (sum % 2) + '0';
            carry = sum/2;
        }

        reverse(result.begin(), result.end());
        return result;
    }
};