class Solution {
public:
    bool sumGame(string num) {
        int n = num.size();
        int half = n/2;

        int leftSum = 0;
        int rightSum = 0;
        int leftQ = 0;
        int rightQ = 0;

        for (int i=0; i<half; i++) {
            if (num[i] == '?') {
                leftQ++;
            }
            else {
                leftSum += num[i] - '0';
            }
        }

        for (int i=half; i<n; i++) {
            if (num[i] == '?') {
                rightQ++;
            }
            else
                rightSum += num[i] - '0';
        }

        if ((leftQ + rightQ) % 2 == 1) {
            return true;
        }

        int diff = leftSum - rightSum;
        int qDiff = rightQ - leftQ;

        return diff != 9 * qDiff / 2;
    }
};

/*
-------------------------------------------------------
Problem 1927. Sum Game

Approach : Mathematical Game Theory
Pattern  : Greedy / Invariant

Time      : O(n)
Aux Space : O(1)

Key Insight:
Alice wants the two half-sums to be different.
Bob wants them to be equal.

Let:
    leftSum  = sum of known digits in the left half
    rightSum = sum of known digits in the right half
    leftQ    = number of '?' in the left half
    rightQ   = number of '?' in the right half

If the number of '?' characters is odd, Alice can always
make the final sums different.

Otherwise, consider the difference:

    diff = leftSum - rightSum

Bob can force equality only when the existing difference
can be exactly compensated by the '?' characters.

Each pair of '?' (one on each side) can change the
difference by at most 9.

Therefore Bob can win only when:

    diff == 9 * (rightQ - leftQ) / 2

Otherwise Alice wins.

-------------------------------------------------------
*/