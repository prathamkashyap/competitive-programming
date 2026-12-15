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

#include <string>
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
private:
    const vector<int> daysInMonth = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int toDayOfYear(const string& date) {
        int month = stoi(date.substr(0, 2));
        int day = stoi(date.substr(3, 2));

        for (int i = 0; i < month - 1; i++) {
            day += daysInMonth[i];
        }

        return day;
    }

public:
    int countDaysTogether(
        string arriveAlice,
        string leaveAlice,
        string arriveBob,
        string leaveBob
    ) {
        int startAlice = toDayOfYear(arriveAlice);
        int endAlice = toDayOfYear(leaveAlice);

        int startBob = toDayOfYear(arriveBob);
        int endBob = toDayOfYear(leaveBob);

        int overlapStart = max(startAlice, startBob);
        int overlapEnd = min(endAlice, endBob);

        return max(0, overlapEnd - overlapStart + 1);
    }
};