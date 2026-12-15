/* 
cleanest O(n) solution. 
*/

// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         int rob1=0, rob2 = 0;
//         int size = nums.size();
//         int temp;
//         for (int i=0; i<size; i++) {
//             temp = max(nums[i]+rob1, rob2);
//             rob1 = rob2;
//             rob2 = temp;
//         }
//         return rob2;

//     }
// };

class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0;
        int prev1 = 0;

        for (int money : nums) {
            int current = max(prev1, prev2 + money);
            prev2 = prev1;
            prev1 = current;
        }

        return prev1;
    }
};