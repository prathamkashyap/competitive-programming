class Solution {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {
        for (int i = 0; i < flowerbed.size(); i++) {
            if (flowerbed[i] == 0 &&
                (i == 0 || flowerbed[i - 1] == 0) &&
                (i == flowerbed.size() - 1 || flowerbed[i + 1] == 0)) {

                flowerbed[i] = 1;
                n--;

                if (n == 0)
                    return true;
            }
        }

        return n <= 0;
    }
};

/*
-------------------------------------------------------
Problem 605. Can Place Flowers

Approach : Greedy
Pattern  : Array Traversal / Local Decisions

Time      : O(n)
Aux Space : O(1)

Key Insight:
A flower can be planted at position `i` when:

    - The current position is empty.
    - The left position is empty or does not exist.
    - The right position is empty or does not exist.

Whenever a valid position is found, plant a flower
immediately. This greedy choice is optimal because
planting at the earliest available position leaves
maximum space for the remaining flowers.

-------------------------------------------------------
*/