/** 
 * Forward declaration of guess API.
 * @param  num   your guess
 * @return 	     -1 if num is higher than the picked number
 *			      1 if num is lower than the picked number
 *               otherwise return 0
 * int guess(int num);
 */

/*
-------------------------------------------------------
Problem 374. Guess Number Higher or Lower

Approach : Binary Search
Pattern  : Binary Search

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
The picked number lies between 1 and n.

For the middle value:
- guess(mid) == 0 -> found the answer
- guess(mid) == -1 -> mid is higher than the pick
- guess(mid) == 1 -> mid is lower than the pick

Therefore, eliminate half of the search space after
every guess.

-------------------------------------------------------
*/

class Solution {
public:
    int guessNumber(int n) {
        int left = 1;
        int right = n;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            int result = guess(mid);

            if (result == 0)
                return mid;
            else if (result == -1)
                right = mid - 1;
            else
                left = mid + 1;
        }

        return -1;
    }
};