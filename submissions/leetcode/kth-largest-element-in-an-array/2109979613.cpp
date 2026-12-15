class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        nth_element(nums.begin(),
                    nums.begin() + nums.size() - k,
                    nums.end());

        return nums[nums.size() - k];
    }
};

/*
Time Complexity:
Average: O(n)
Worst:   O(n²)

Auxiliary Space:
O(1)
*/