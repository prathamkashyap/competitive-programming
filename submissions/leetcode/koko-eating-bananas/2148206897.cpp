/*
-------------------------------------------------------
Problem 875. Koko Eating Bananas

Approach : Binary Search on Answer
Pattern  : Binary Search, Monotonic Predicate

Time      : O(n log M)
Aux Space : O(1)
Output    : O(1)

Key Insight:
The eating speed lies in [1, max(piles)].

For a candidate speed k, the required hours are:

    sum(ceil(pile / k))

Using integer arithmetic:

    ceil(pile / k) = (pile + k - 1) / k

If the required hours <= h, speed k is feasible.
Otherwise, k is too slow.

Binary search for the smallest feasible speed.

-------------------------------------------------------
*/

class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int left = 1;
        int right = *max_element(piles.begin(), piles.end());

        while (left < right) {
            int mid = left + (right - left) / 2;

            long long hours = 0;

            for (int pile : piles) {
                hours += (pile + mid - 1) / mid;
            }

            if (hours <= h)
                right = mid;
            else
                left = mid + 1;
        }

        return left;
    }
};