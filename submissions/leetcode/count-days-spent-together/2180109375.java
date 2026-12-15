/*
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
*/

class Solution {
    private final int[] daysInMonth = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    private int toDayOfYear(String date) {
        int month = Integer.parseInt(date.substring(0, 2));
        int day = Integer.parseInt(date.substring(3, 5));

        for (int i = 0; i < month - 1; i++) {
            day += daysInMonth[i];
        }

        return day;
    }

    public int countDaysTogether(
        String arriveAlice,
        String leaveAlice,
        String arriveBob,
        String leaveBob
    ) {
        int startAlice = toDayOfYear(arriveAlice);
        int endAlice = toDayOfYear(leaveAlice);

        int startBob = toDayOfYear(arriveBob);
        int endBob = toDayOfYear(leaveBob);

        int overlapStart = Math.max(startAlice, startBob);
        int overlapEnd = Math.min(endAlice, endBob);

        return Math.max(0, overlapEnd - overlapStart + 1);
    }
}