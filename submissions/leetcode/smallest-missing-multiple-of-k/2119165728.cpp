class Solution {
public:
    int missingMultiple(vector<int>& nums, int k) {
        unordered_set<int> seen(nums.begin(), nums.end());
        int multiple = k;

        while (seen.count(multiple)) {
            multiple += k;
        }

        return multiple;
    }
};

/*
-------------------------------------------------------
Problem 3718. Smallest Missing Multiple of K

Approach : Hash Set
Pattern  : Hashing / Number Theory

Time      : O(n + m)
Aux Space : O(n)

Key Insight:
Only multiples of `k` can be answers.

Store all elements of `nums` in a hash set, then check:

    k, 2k, 3k, ...

The first multiple that is not present is the smallest
missing multiple of k.

Since the answer can be at most (n + 1) * k, we need to
check only O(n) multiples.

-------------------------------------------------------
*/