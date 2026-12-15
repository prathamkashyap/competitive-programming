class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();
        
        unordered_map<int, int> nextGreater;
        vector<int> arr(n, -1);

        for (int i = 0; i < m; ++i) {
            for (int j = i + 1; j < m; ++j) {
                if (nums2[j] > nums2[i]) {
                    nextGreater[nums2[i]] = nums2[j];
                    break;
                }
            }
            if (nextGreater.find(nums2[i]) == nextGreater.end()) {
                nextGreater[nums2[i]] = -1;
            }
        }

        for (int i = 0; i < n; ++i) {
            arr[i] = nextGreater[nums1[i]];
        }

        // for (int i=0; i<n; i++){
        //     for (int j=0; j<m; j++){
        //         if (nums2[j] == nums1[i]){
        //             for (int k=j+1; k<m; k++){
        //                 if (nums2[k] > nums2[j]) {
        //                     arr.push_back(nums2[k]);
        //                     break;
        //                 }
        //                 if (nums2[m-1] <= nums2[j]) arr.push_back(-1);
        //             }
        //         }
        //     }
        // }
        return arr;
    }
};