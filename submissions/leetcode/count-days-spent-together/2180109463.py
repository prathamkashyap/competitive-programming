"""
-------------------------------------------------------
Problem 2409. Count Days Spent Together

Approach : Date Conversion + Interval Intersection
Pattern  : Strings, Math, Intervals

Time      : O(1)
Aux Space : O(1)

Key Insight:
Convert each date to its day number in the year.
The overlap is [max(start dates), min(end dates)].

Return max(0, overlapEnd - overlapStart + 1).

-------------------------------------------------------
"""

class Solution:
    def countDaysTogether(
        self,
        arriveAlice: str,
        leaveAlice: str,
        arriveBob: str,
        leaveBob: str
    ) -> int:
        days_in_month = [
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        ]

        def to_day_of_year(date: str) -> int:
            month = int(date[:2])
            day = int(date[3:])

            return sum(days_in_month[:month - 1]) + day

        start_alice = to_day_of_year(arriveAlice)
        end_alice = to_day_of_year(leaveAlice)

        start_bob = to_day_of_year(arriveBob)
        end_bob = to_day_of_year(leaveBob)

        overlap_start = max(start_alice, start_bob)
        overlap_end = min(end_alice, end_bob)

        return max(0, overlap_end - overlap_start + 1)