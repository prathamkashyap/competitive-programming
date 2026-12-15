class Solution {
public:
    int largestAltitude(vector<int>& gain) {
        int altitude = 0;
        int highest = 0;

        for (int x : gain) {
            altitude += x;
            highest = max(highest, altitude);
        }

        return highest;
    }
};

/*
-------------------------------------------------------
Problem 1732. Find the Highest Altitude

Approach : Prefix Sum
Pattern  : Array / Prefix Sum

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Start at altitude 0 and continuously add each gain.
The maximum prefix sum represents the highest altitude
reached during the trip.

-------------------------------------------------------
*/