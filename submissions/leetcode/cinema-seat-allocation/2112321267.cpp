class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>>& reservedSeats) {
        unordered_map<int, int> reserved;

        for (auto& seat : reservedSeats) {
            int row = seat[0];
            int col = seat[1];

            reserved[row] |= (1 << col);
        }

        int answer = (n - reserved.size()) * 2;

        int leftGroup = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5);
        int middleGroup = (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7);
        int rightGroup = (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9);

        for (auto& [row, mask] : reserved) {
            bool left = (mask & leftGroup) == 0;
            bool right = (mask & rightGroup) == 0;
            bool middle = (mask & middleGroup) == 0;

            if (left && right)
                answer += 2;
            else if (left || right || middle)
                answer += 1;
        }

        return answer;
    }
};

/*
-------------------------------------------------------
Problem 1386. Cinema Seat Allocation

Approach : Bitmask + Greedy
Pattern  : Bit Manipulation, Hash Map, Greedy

Time      : O(r)
Aux Space : O(r)

where r = number of reserved seats.

Key Insight:
Only rows containing reserved seats need to be examined.
Every completely empty row can accommodate two families.
For affected rows, check whether the left, middle, or right
group of four seats is available using bitmasks.

-------------------------------------------------------
*/