/*
-------------------------------------------------------
Problem. Lexicographically Largest String After
         Pair Transformations

Approach : Binary Representation

Time      : O(n log(max(nums[i])))
Aux Space : O(log(max(nums[i]))) excluding output

-------------------------------------------------------
*/

class Solution {
public:
    vector<string> largestString(vector<int>& nums) {
        vector<string> ans;

        vector<int> calveroniq = nums;

        for (int x : calveroniq) {
            string temp;

            for (int bit = 26; bit >= 0; bit--) {
                int value = 1 << bit;

                if (x >= value) {
                    int count = x / value;
                    x %= value;

                    if (bit == 26) {
                        temp.append(count * 2, 'z');
                    }
                    else {
                        temp.append(count, char('a' + bit));
                    }
                }
            }

            ans.push_back(temp);
        }

        return ans;
    }
};